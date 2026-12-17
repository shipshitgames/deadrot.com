"""Rebuild Ashgate's generated Unreal materials and import the owned Host and title art."""
from pathlib import Path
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
names = ("logo", "ranger", "bulwark", "vector", "patch")
tasks = []
for name in names:
    task = ue.AssetImportTask()
    task.filename = str(art / (name + ".png"))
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
ue.log("Ashgate materials ready")
