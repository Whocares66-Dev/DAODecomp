namespace std { class wstring { public: int data[7]; wstring(const char*); ~wstring(); }; }
typedef std::wstring String;
namespace Eclipse { class PlatformWin32 { public: void LoadCursors(); void LoadCursorFile(String*); }; }
// FUNCTION: 0x004158C0
void Eclipse::PlatformWin32::LoadCursors() {
    { std::wstring name("area_transition.cur"); LoadCursorFile(&name); }
    { std::wstring name("area_transition_pressed.cur"); LoadCursorFile(&name); }
    { std::wstring name("attack.cur"); LoadCursorFile(&name); }
    { std::wstring name("attack_pressed.cur"); LoadCursorFile(&name); }
    { std::wstring name("chest.cur"); LoadCursorFile(&name); }
    { std::wstring name("chest_pressed.cur"); LoadCursorFile(&name); }
    { std::wstring name("close.cur"); LoadCursorFile(&name); }
    { std::wstring name("close_pressed.cur"); LoadCursorFile(&name); }
    { std::wstring name("converse.cur"); LoadCursorFile(&name); }
    { std::wstring name("converse_pressed.cur"); LoadCursorFile(&name); }
    { std::wstring name("destroy.cur"); LoadCursorFile(&name); }
    { std::wstring name("destroy_pressed.cur"); LoadCursorFile(&name); }
    { std::wstring name("dialog.cur"); LoadCursorFile(&name); }
    { std::wstring name("dialog_pressed.cur"); LoadCursorFile(&name); }
    { std::wstring name("disabled_unlock.cur"); LoadCursorFile(&name); }
    { std::wstring name("disabled_unlock_pressed.cur"); LoadCursorFile(&name); }
    { std::wstring name("disarm.cur"); LoadCursorFile(&name); }
    { std::wstring name("disarm_pressed.cur"); LoadCursorFile(&name); }
    { std::wstring name("door.cur"); LoadCursorFile(&name); }
    { std::wstring name("door_pressed.cur"); LoadCursorFile(&name); }
    { std::wstring name("dragging.cur"); LoadCursorFile(&name); }
    { std::wstring name("examine.cur"); LoadCursorFile(&name); }
    { std::wstring name("examine_pressed.cur"); LoadCursorFile(&name); }
    { std::wstring name("flip_cover.cur"); LoadCursorFile(&name); }
    { std::wstring name("flip_cover_pressed.cur"); LoadCursorFile(&name); }
    { std::wstring name("hand.cur"); LoadCursorFile(&name); }
    { std::wstring name("hand2.cur"); LoadCursorFile(&name); }
    { std::wstring name("ibeam.cur"); LoadCursorFile(&name); }
    { std::wstring name("ibeam_pressed.cur"); LoadCursorFile(&name); }
    { std::wstring name("invalid.cur"); LoadCursorFile(&name); }
    { std::wstring name("invalid_pressed.cur"); LoadCursorFile(&name); }
    { std::wstring name("invalid_move.cur"); LoadCursorFile(&name); }
    { std::wstring name("open.cur"); LoadCursorFile(&name); }
    { std::wstring name("open_inventory.cur"); LoadCursorFile(&name); }
    { std::wstring name("open_inventory_pressed.cur"); LoadCursorFile(&name); }
    { std::wstring name("open_pressed.cur"); LoadCursorFile(&name); }
    { std::wstring name("panning.cur"); LoadCursorFile(&name); }
    { std::wstring name("panning1.cur"); LoadCursorFile(&name); }
    { std::wstring name("panning1_h.cur"); LoadCursorFile(&name); }
    { std::wstring name("panning1_v.cur"); LoadCursorFile(&name); }
    { std::wstring name("panning_h.cur"); LoadCursorFile(&name); }
    { std::wstring name("panning_v.cur"); LoadCursorFile(&name); }
    { std::wstring name("party_member.cur"); LoadCursorFile(&name); }
    { std::wstring name("standard.cur"); LoadCursorFile(&name); }
    { std::wstring name("standard_pressed.cur"); LoadCursorFile(&name); }
    { std::wstring name("standard_targeting.cur"); LoadCursorFile(&name); }
    { std::wstring name("standard_targeting_pressed.cur"); LoadCursorFile(&name); }
    { std::wstring name("target_circle.cur"); LoadCursorFile(&name); }
    { std::wstring name("target_circle_invalid.cur"); LoadCursorFile(&name); }
    { std::wstring name("target_circle_pressed.cur"); LoadCursorFile(&name); }
    { std::wstring name("target_cone.cur"); LoadCursorFile(&name); }
    { std::wstring name("target_cone_invalid.cur"); LoadCursorFile(&name); }
    { std::wstring name("target_cone_pressed.cur"); LoadCursorFile(&name); }
    { std::wstring name("target_creature.cur"); LoadCursorFile(&name); }
    { std::wstring name("target_creatureLock.cur"); LoadCursorFile(&name); }
    { std::wstring name("target_creatureLock_pressed.cur"); LoadCursorFile(&name); }
    { std::wstring name("target_creature_invalid.cur"); LoadCursorFile(&name); }
    { std::wstring name("target_creature_pressed.cur"); LoadCursorFile(&name); }
    { std::wstring name("target_inactive.cur"); LoadCursorFile(&name); }
    { std::wstring name("target_pressed.cur"); LoadCursorFile(&name); }
    { std::wstring name("topple.cur"); LoadCursorFile(&name); }
    { std::wstring name("topple_pressed.cur"); LoadCursorFile(&name); }
    { std::wstring name("trigger_trap.cur"); LoadCursorFile(&name); }
    { std::wstring name("trigger_trap_pressed.cur"); LoadCursorFile(&name); }
    { std::wstring name("unlock.cur"); LoadCursorFile(&name); }
    { std::wstring name("unlock_pressed.cur"); LoadCursorFile(&name); }
    { std::wstring name("use.cur"); LoadCursorFile(&name); }
    { std::wstring name("use_pressed.cur"); LoadCursorFile(&name); }
    { std::wstring name("hidden_cursor.cur"); LoadCursorFile(&name); }
}

