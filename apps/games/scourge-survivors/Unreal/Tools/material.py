"""Generate the mobile two-sided vertex-color material with the Unreal editor."""
import unreal

path = "/Game/M_Ashgate"
assets = unreal.EditorAssetLibrary
if not assets.does_asset_exist(path):
    material = unreal.AssetToolsHelpers.get_asset_tools().create_asset(
        "M_Ashgate", "/Game", unreal.Material, unreal.MaterialFactoryNew()
    )
    material.set_editor_property("shading_model", unreal.MaterialShadingModel.MSM_UNLIT)
    material.set_editor_property("two_sided", True)
    edit = unreal.MaterialEditingLibrary
    color = edit.create_material_expression(material, unreal.MaterialExpressionVertexColor, -320, 0)
    if not edit.connect_material_property(color, "", unreal.MaterialProperty.MP_EMISSIVE_COLOR):
        raise RuntimeError("Unable to wire vertex color to emissive")
    if not assets.save_loaded_asset(material):
        raise RuntimeError("Could not save " + path)
unreal.log("Ashgate material ready")
