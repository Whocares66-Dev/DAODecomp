class GFxFontDataCompactedSwf {
public:
    int unk0[8];
    void* unk20;
    void FUN_00985E50(void* value);
};
// Replaces the referenced object, retaining the new one and releasing the old one.
// FUNCTION: 0x00985E50
void GFxFontDataCompactedSwf::FUN_00985E50(void* value) {
    if (value) (*(void (__thiscall ***)(void*))((char*)value + 8))[0](value);
    if (unk20) (*(void (__fastcall ***)(void*, int))((char*)unk20 + 8))[1](unk20, 0);
    unk20 = value;
}
