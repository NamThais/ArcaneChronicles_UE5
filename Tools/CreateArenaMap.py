"""Run from Unreal Editor: File > Execute Python Script. Save any open map first."""
import unreal

MAP = "/Game/Maps/L_ArcaneArena"
level = unreal.get_editor_subsystem(unreal.LevelEditorSubsystem)
if level.is_in_play_in_editor():
    raise RuntimeError("Stop Play In Editor before creating the map.")
if unreal.EditorAssetLibrary.does_asset_exist(MAP):
    unreal.log("Map already exists; not overwriting: " + MAP)
    if not level.load_level(MAP):
        raise RuntimeError("Unable to load existing arena map.")
else:
    unreal.EditorAssetLibrary.make_directory("/Game/Maps")
    if not level.new_level(MAP, False):
        raise RuntimeError("Unable to create arena map.")
    unreal.log("Created: " + MAP)
unreal.log("Set Editor Startup Map and Game Default Map to L_ArcaneArena in Project Settings > Maps & Modes.")
unreal.log("Press Play. The C++ GameMode creates the arena and demo enemies at runtime.")
