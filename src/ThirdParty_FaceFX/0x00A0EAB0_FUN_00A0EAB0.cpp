namespace OC3Ent { namespace Face {
void FxFree(void*, int);
struct FxArray { ~FxArray(); };
}}
// Releases each live element and the vector's allocation.
// FUNCTION: 0x00A0EAB0
void __fastcall FUN_00A0EAB0(int* p) {
    int i = p[0];
    int end = p[2] * 16 + i;
    for (; i != end; i += 16) {
        if (i != 0) reinterpret_cast<OC3Ent::Face::FxArray*>(i)->~FxArray();
    }
    OC3Ent::Face::FxFree((void*)p[0], p[1] << 4);
    p[0] = 0; p[2] = 0; p[1] = 0;
}
