struct Helper { int pad[12]; float FUN_00960880(int value); };
struct GFxFontDataCompactedGfx { int pad0[25]; int field_0x64; float vfunction12(int param_2); };
extern float DAT_00B4CC88;
// FUNCTION: 0x009610F0
float GFxFontDataCompactedGfx::vfunction12(int param_2) {
    if (param_2 == -1) return DAT_00B4CC88;
    int count = field_0x64;
    return ((Helper*)((char*)this + 0x30))->FUN_00960880(param_2) * 1024.0f / (unsigned int)count;
}
