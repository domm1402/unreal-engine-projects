# Run in Unreal Editor: Tools > Execute Python Script.
# Creates native Blueprint children and the playable map, then imports the low-poly coffin meshes.
import os
import unreal

ROOT = "/Game/CoffinRunaway"
for folder in [ROOT, ROOT + "/Blueprints", ROOT + "/Maps", ROOT + "/Art"]:
    unreal.EditorAssetLibrary.make_directory(folder)

tools = unreal.AssetToolsHelpers.get_asset_tools()
def make_bp(name, parent):
    path = ROOT + "/Blueprints/" + name
    bp = unreal.EditorAssetLibrary.load_asset(path)
    if bp:
        return bp
    factory = unreal.BlueprintFactory()
    factory.set_editor_property("parent_class", parent)
    bp = tools.create_asset(name, ROOT + "/Blueprints", unreal.Blueprint, factory)
    if bp:
        unreal.EditorAssetLibrary.save_loaded_asset(bp)
    return bp

pawn_class = unreal.load_class(None, "/Script/CoffinRunaway.CoffinPawn")
mode_class = unreal.load_class(None, "/Script/CoffinRunaway.CoffinRunawayGameMode")
pawn_bp = make_bp("BP_CoffinPawn", pawn_class)
mode_bp = make_bp("BP_CoffinRunawayGameMode", mode_class)
if not pawn_bp or not mode_bp:
    raise RuntimeError("Blueprint creation failed. Compile the C++ project first.")

mode_defaults = mode_bp.generated_class().get_default_object()
mode_defaults.set_editor_property("default_pawn_class", pawn_bp.generated_class())
unreal.EditorAssetLibrary.save_loaded_asset(mode_bp)

# Import the hand-authored low-poly coffin shell and lid OBJ files.
project_dir = unreal.Paths.project_dir()
obj_dir = os.path.join(project_dir, "SourceArt", "OBJ")
for mesh_name in ["CR_CoffinBody_LowPoly", "CR_CoffinLid_LowPoly"]:
    source = os.path.join(obj_dir, mesh_name + ".obj")
    if os.path.isfile(source):
        task = unreal.AssetImportTask()
        task.set_editor_property("filename", source)
        task.set_editor_property("destination_path", ROOT + "/Art")
        task.set_editor_property("destination_name", mesh_name)
        task.set_editor_property("automated", True)
        task.set_editor_property("replace_existing", True)
        task.set_editor_property("save", True)
        tools.import_asset_tasks([task])

body_mesh = unreal.EditorAssetLibrary.load_asset(ROOT + "/Art/CR_CoffinBody_LowPoly")
lid_mesh = unreal.EditorAssetLibrary.load_asset(ROOT + "/Art/CR_CoffinLid_LowPoly")
try:
    defaults = pawn_bp.generated_class().get_default_object()
    shell = defaults.get_editor_property("coffin_shell")
    lid = defaults.get_editor_property("coffin_lid")
    if body_mesh and shell:
        shell.set_static_mesh(body_mesh)
        shell.set_relative_scale3d(unreal.Vector(1.0, 1.0, 1.0))
    if lid_mesh and lid:
        lid.set_static_mesh(lid_mesh)
        lid.set_relative_scale3d(unreal.Vector(1.0, 1.0, 1.0))
        lid.set_relative_location(unreal.Vector(0.0, 0.0, 72.0))
    unreal.EditorAssetLibrary.save_loaded_asset(pawn_bp)
except Exception as error:
    unreal.log_warning("Meshes imported. Assign them to CoffinShell/CoffinLid manually if component assignment failed: " + str(error))

map_path = ROOT + "/Maps/Runaway"
if unreal.EditorAssetLibrary.does_asset_exist(map_path):
    unreal.EditorLevelLibrary.load_level(map_path)
else:
    unreal.EditorLevelLibrary.new_level(map_path)
world = unreal.EditorLevelLibrary.get_editor_world()
world.get_world_settings().set_editor_property("default_game_mode", mode_bp.generated_class())
unreal.EditorLevelLibrary.spawn_actor_from_class(
    unreal.PlayerStart, unreal.Vector(-450.0, 0.0, 300.0), unreal.Rotator(0.0, 0.0, 0.0)
)
unreal.EditorLoadingAndSavingUtils.save_current_level()
unreal.log("Coffin Runaway starter map, Blueprint classes, and low-poly coffin meshes created. Press Play.")
