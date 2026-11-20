namespace OC3Ent { namespace Face {
struct FxName { ~FxName(); char pad[0x18]; };
void FxFree(void* p, unsigned n);
struct NameArray {
    FxName** data; unsigned cap; unsigned size;
    __forceinline void Destroy() {
        FxFree(data, cap * 4);
        data = 0; size = 0; cap = 0;
    }
};
extern NameArray* DAT_00C4BD60;
} }
using namespace OC3Ent::Face;
__forceinline void DestroyArray(NameArray* p) { if (p) p->Destroy(); }

// Destroys the global FxName pointer array and frees it.
// FUNCTION: 0x00A0DD80
void FUN_00A0DD80()
{
    if (DAT_00C4BD60 != 0) {
        unsigned n = DAT_00C4BD60->size;
        for (unsigned i = 0; i < n; ++i) {
            FxName** slot = &DAT_00C4BD60->data[i];
            if (*slot != 0) {
                (*slot)->~FxName();
            }
            FxFree(*slot, 0x18);
            *slot = 0;
        }
        NameArray* a = DAT_00C4BD60;
        FxName** p = (FxName** volatile&)a->data;
        (FxName** volatile&)a->data = 0;
        unsigned c = (volatile unsigned&)a->cap;
        a->cap = 0;
        (volatile unsigned&)a->size = 0;
        FxFree(p, c * 4);
        DestroyArray(DAT_00C4BD60);
        FxFree(DAT_00C4BD60, 0xc);
        DAT_00C4BD60 = 0;
    }
}
