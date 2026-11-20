namespace OC3Ent { namespace Face {
void* __cdecl FxAlloc(unsigned int);
struct FxName { void FUN_00A09900(const char*); static FxName NullName; };
extern void* DAT_00C3FD28;
extern FxName DAT_00C4BD5C;
extern FxName DAT_00C4BD48;
}}
// FUNCTION: 0x00A09B50
void FUN_00A09B50() {
    if (!OC3Ent::Face::DAT_00C3FD28) {
        void* p = OC3Ent::Face::FxAlloc(8);
        OC3Ent::Face::DAT_00C3FD28 = p;
        if (p) {
            ((int*)p)[0] = 0;
            ((int*)p)[1] = 0;
        }
        OC3Ent::Face::FxName::NullName.FUN_00A09900("");
        OC3Ent::Face::DAT_00C4BD5C.FUN_00A09900("Default");
        OC3Ent::Face::DAT_00C4BD48.FUN_00A09900("NewActor");
    }
}
