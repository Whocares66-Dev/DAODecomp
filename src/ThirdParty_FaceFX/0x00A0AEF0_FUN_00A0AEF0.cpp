namespace OC3Ent { namespace Face { struct FxAnimGroup { ~FxAnimGroup(); }; void FxFree(void*, int); } }
struct Holder { OC3Ent::Face::FxAnimGroup* group; void FUN_00A0A8D0(); void Destroy(); };
// FUNCTION: 0x00A0AEF0
void Holder::Destroy() {
    FUN_00A0A8D0();
    if (group) {
        group->~FxAnimGroup();
        OC3Ent::Face::FxFree(group, 0x1c);
        group = 0;
    }
}
