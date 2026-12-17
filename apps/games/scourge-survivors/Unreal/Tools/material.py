"""Rebuild Ashgate's generated Unreal materials and import the owned Host, title art and audio."""
from pathlib import Path
import shutil
import subprocess
import unreal as ue

project = Path(__file__).resolve().parents[1]
assets = ue.EditorAssetLibrary
tools = ue.AssetToolsHelpers.get_asset_tools()
edit = ue.MaterialEditingLibrary


def material(name):
    path = "/Game/" + name
    if assets.does_asset_exist(path):
        result = assets.load_asset(path)
        edit.delete_all_material_expressions(result)
    else:
        result = tools.create_asset(name, "/Game", ue.Material, ue.MaterialFactoryNew())
    result.set_editor_property("shading_model", ue.MaterialShadingModel.MSM_UNLIT)
    result.set_editor_property("two_sided", True)
    return result


def expression(mat, kind, **properties):
    node = edit.create_material_expression(mat, kind, -850, 0)
    for name, value in properties.items():
        node.set_editor_property(name, value)
    return node


def wire(source, target, name):
    node, output = source if isinstance(source, tuple) else (source, "")
    if not edit.connect_material_expressions(node, output, target, name):
        raise RuntimeError("Cannot connect " + name)


def shader(mat, filename, **sources):
    pins = []
    for name in sources:
        pin = ue.CustomInput()
        pin.set_editor_property("input_name", name)
        pins.append(pin)
    code = (project / "Shaders" / filename).read_text()
    node = expression(mat, ue.MaterialExpressionCustom, description=filename, code=code,
                      inputs=pins, output_type=ue.CustomMaterialOutputType.CMOT_FLOAT3)
    for name, source in sources.items():
        wire(source, node, name)
    return node


def save(mat, color):
    if not edit.connect_material_property(color, "", ue.MaterialProperty.MP_EMISSIVE_COLOR):
        raise RuntimeError("Cannot connect emissive color")
    edit.layout_material_expressions(mat)
    if not assets.save_loaded_asset(mat, False):
        raise RuntimeError("Cannot save " + mat.get_name())


stage = material("M_Ashgate")
paint = expression(stage, ue.MaterialExpressionVertexColor)
save(stage, shader(stage, "Foundry.ush",
                   Paint=paint, FinishId=(paint, "A"),
                   Place=expression(stage, ue.MaterialExpressionWorldPosition),
                   Viewer=expression(stage, ue.MaterialExpressionCameraPositionWS),
                   ScreenUV=expression(stage, ue.MaterialExpressionScreenPosition),
                   FrameSize=expression(stage, ue.MaterialExpressionViewSize),
                   Clock=expression(stage, ue.MaterialExpressionTime)))

# Blender exports a single draw with a finish and slide selector in UV0.
weapon = material("M_Pyre")
uv = expression(weapon, ue.MaterialExpressionTextureCoordinate)
sockets = expression(weapon, ue.MaterialExpressionVectorParameter, parameter_name="Sockets",
                     use_custom_primitive_data=True, primitive_data_index=0)
slides = expression(weapon, ue.MaterialExpressionVectorParameter, parameter_name="Slides",
                    use_custom_primitive_data=True, primitive_data_index=4)
slide = shader(weapon, "Slide.ush", FinishUV=uv, Slides=slides)
travel = expression(weapon, ue.MaterialExpressionTransform,
                    transform_source_type=ue.MaterialVectorCoordTransformSource.TRANSFORMSOURCE_LOCAL)
wire(slide, travel, "")
if not edit.connect_material_property(travel, "", ue.MaterialProperty.MP_WORLD_POSITION_OFFSET):
    raise RuntimeError("Cannot connect cannon recoil")
save(weapon, shader(weapon, "Pyre.ush", FinishUV=uv, Sockets=sockets, Slides=slides,
                    Surface=expression(weapon, ue.MaterialExpressionPixelNormalWS),
                    ModelPos=expression(weapon, ue.MaterialExpressionLocalPosition,
                                        included_offsets=ue.PositionIncludedOffsets.EXCLUDE_OFFSETS),
                    EyeDir=expression(weapon, ue.MaterialExpressionCameraVectorWS)))
task = ue.AssetImportTask()
task.filename = str(project.parents[3] / "packages/assets/models/pyre-cannon/pyre-cannon.glb")
task.destination_path = "/Game/Pyre"
task.automated = True
task.replace_existing = True
task.save = True
tools.import_asset_tasks([task])
gun = assets.load_asset("/Game/Pyre/pyre-cannon/StaticMeshes/pyre-cannon")
if not gun:
    raise RuntimeError("Missing Pyre cannon. Fetch the model with Git LFS.")
gun.set_material(0, weapon)
if not assets.save_loaded_asset(gun, False):
    raise RuntimeError("Cannot save the Pyre cannon")

host_root = "/Game/Host/scourge-host/"
mesh_path = host_root + "StaticMeshes/scourge-host"
if not assets.does_asset_exist(mesh_path):
    task = ue.AssetImportTask()
    task.filename = str(project.parents[3] / "packages/assets/models/scourge-host/scourge-host.glb")
    task.destination_path = "/Game/Host"
    task.automated = True
    task.save = True
    tools.import_asset_tasks([task])
mesh = assets.load_asset(mesh_path)
if not mesh:
    raise RuntimeError("Missing Scourge Host. Fetch the model with Git LFS before building.")
if mesh.get_num_lods() == 1:
    reduction = ue.StaticMeshReductionOptions()
    reduction.auto_compute_lod_screen_size = True
    reduction.reduction_settings = [
        ue.StaticMeshReductionSettings(percent_triangles=fraction)
        for fraction in (1.0, .24, .065, .018)
    ]
    ue.get_default_object(ue.StaticMeshEditorSubsystem).set_lods(mesh, reduction)
    assets.save_loaded_asset(mesh)

host = material("M_Host")
pose = expression(host, ue.MaterialExpressionVectorParameter, parameter_name="Pose",
                  use_custom_primitive_data=True, primitive_data_index=0)
local = expression(host, ue.MaterialExpressionLocalPosition,
                   included_offsets=ue.PositionIncludedOffsets.EXCLUDE_OFFSETS)
motion = expression(host, ue.MaterialExpressionVectorParameter, parameter_name="Locomotion",
                    use_custom_primitive_data=True, primitive_data_index=4)
plane = expression(host, ue.MaterialExpressionVectorParameter, parameter_name="Incline",
                   use_custom_primitive_data=True, primitive_data_index=8)
levels = expression(host, ue.MaterialExpressionVectorParameter, parameter_name="Levels",
                    use_custom_primitive_data=True, primitive_data_index=12)
stride = shader(host, "Stride.ush", Rest=local, Pose=pose, Motion=motion, Incline=plane, Levels=levels)
offset = expression(host, ue.MaterialExpressionTransform,
                    transform_source_type=ue.MaterialVectorCoordTransformSource.TRANSFORMSOURCE_LOCAL)
wire(stride, offset, "")
if not edit.connect_material_property(offset, "", ue.MaterialProperty.MP_WORLD_POSITION_OFFSET):
    raise RuntimeError("Cannot connect host movement")
texture = assets.load_asset(host_root + "Textures/texture_pbr_20250901")
save(host, shader(host, "Chitin.ush", Pose=pose, Motion=motion,
                  Hide=expression(host, ue.MaterialExpressionTextureSample, texture=texture),
                  Surface=expression(host, ue.MaterialExpressionPixelNormalWS),
                  Place=expression(host, ue.MaterialExpressionWorldPosition),
                  Viewer=expression(host, ue.MaterialExpressionCameraPositionWS)))

# The imported material needs the Interchange plugin and cooks two unused 4K maps.
imported = host_root + "Materials/Material_001"
if assets.does_asset_exist(imported):
    mesh.set_material(0, host)
    if not assets.save_loaded_asset(mesh, False):
        raise RuntimeError("Cannot save the Scourge Host")
    for unused in (imported, host_root + "Textures/texture_pbr_20250901_normal",
                   host_root + "Textures/texture_pbr_20250901_metallic-texture_pbr_20250901_roughness"):
        if not assets.delete_asset(unused):
            raise RuntimeError("Cannot delete " + unused)
art = project.parents[3] / "packages/assets/masters/ui/scourge-survivors-v01"
poster = project / "Intermediate/ashgate.png"
subprocess.run([shutil.which("ffmpeg") or "/opt/homebrew/opt/ffmpeg-full/bin/ffmpeg",
                "-v", "error", "-y", "-i", str(project / "Content/Movies/ashgate.mp4"),
                "-frames:v", "1", str(poster)], check=True)
names = ("ashgate", "logo", "ranger", "bulwark", "vector", "patch")
tasks = []
for name in names:
    task = ue.AssetImportTask()
    task.filename = str(poster if name == "ashgate" else art / (name + ".png"))
    task.destination_path = "/Game/UI"
    task.destination_name = name.upper()
    task.factory = ue.TextureFactory()
    task.automated = True
    task.replace_existing = True
    tasks.append(task)
tools.import_asset_tasks(tasks)
for name in names:
    picture = assets.load_asset("/Game/UI/" + name.upper())
    if not picture:
        raise RuntimeError("Missing title art " + name)
    picture.set_editor_property("lod_group", ue.TextureGroup.TEXTUREGROUP_UI)
    picture.set_editor_property("mip_gen_settings", ue.TextureMipGenSettings.TMGS_NO_MIPMAPS)
    picture.set_editor_property("never_stream", True)
    if not assets.save_loaded_asset(picture, False):
        raise RuntimeError("Cannot save " + name)

# Transcode and import DOOM-style metal music + weapon SFX from packages/assets.
ffmpeg = shutil.which("ffmpeg") or "/opt/homebrew/opt/ffmpeg-full/bin/ffmpeg"
audio_src = project.parents[3] / "packages/assets/games/scourge-survivors/audio"
wav_dir = project / "Intermediate/Audio"
wav_dir.mkdir(parents=True, exist_ok=True)
clips = (
    ("MUSIC_COMBAT", audio_src / "music/ash-reactor.webm", True),
    ("MUSIC_BOSS", audio_src / "music/blood-circuit-ascension.webm", True),
    ("SFX_SHOT", audio_src / "sfx/weapons/shotgun.webm", False),
    ("SFX_NOVA", audio_src / "sfx/weapons/cannon.webm", False),
    ("SFX_HIT", audio_src / "sfx/weapons/pistol-pyre.webm", False),
    ("SFX_DASH", audio_src / "sfx/weapons/smg.webm", False),
    ("SFX_KILL", audio_src / "sfx/weapons/sniper.webm", False),
)
audio_tasks = []
for name, src, _loop in clips:
    if not src.exists():
        raise RuntimeError("Missing audio source " + str(src))
    wav = wav_dir / (name + ".wav")
    subprocess.run(
        [ffmpeg, "-v", "error", "-y", "-i", str(src), "-ar", "44100", "-ac", "2", "-c:a", "pcm_s16le", str(wav)],
        check=True,
    )
    task = ue.AssetImportTask()
    task.filename = str(wav)
    task.destination_path = "/Game/Audio"
    task.destination_name = name
    task.factory = ue.SoundFactory()
    task.automated = True
    task.replace_existing = True
    audio_tasks.append(task)
tools.import_asset_tasks(audio_tasks)
for name, _src, loop in clips:
    sound = assets.load_asset("/Game/Audio/" + name)
    if not sound:
        raise RuntimeError("Missing imported sound " + name)
    sound.set_editor_property("looping", loop)
    if not assets.save_loaded_asset(sound, False):
        raise RuntimeError("Cannot save sound " + name)
ue.log("Ashgate materials and audio ready")
