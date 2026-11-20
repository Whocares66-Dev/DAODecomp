namespace OC3Ent { namespace Face {
class FxName { int value; public: FxName(const char*); ~FxName(); };
class FxAnimSet { public: unsigned short FUN_00A0DB80(); };
}}
using namespace OC3Ent::Face;
FxAnimSet* __cdecl FUN_00A0DBC0(const FxName&);
void __fastcall FUN_00A0F0A0(void*, void*, const char*, unsigned*);
// Looks up a name and forwards its identifier with the original string.
// FUNCTION: 0x00A0F490
void __fastcall FxFace_ProcessName(void* self, void*, const char* name) {
    FxAnimSet* p;
    { FxName tmp(name); p = FUN_00A0DBC0(tmp); }
    unsigned id = p->FUN_00A0DB80();
    FUN_00A0F0A0((char*)self + 0x10, &id, name, &id);
}



