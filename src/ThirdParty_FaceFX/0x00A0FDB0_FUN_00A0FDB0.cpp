struct Object { void FUN_00A0E8A0(bool); void FUN_00A0FD00(); };
struct FxArray { Object** volatile data; volatile unsigned capacity; volatile unsigned size; };
extern FxArray* DAT_00C4BD64;
namespace OC3Ent { namespace Face { void FxFree(void*, unsigned); } }
// Frees each object and clears the global array.
// FUNCTION: 0x00A0FDB0
void FUN_00A0FDB0(bool destroy) {
    FxArray* a = DAT_00C4BD64;
    if (a) {
        unsigned count = a->size;
        for (unsigned i = 0; i < count; ++i) {
            Object* p;
            if (a && (p = a->data[i]) != 0) {
                p->FUN_00A0E8A0(destroy);
                p->FUN_00A0FD00();
                OC3Ent::Face::FxFree(p, 0x44);
                DAT_00C4BD64->data[i] = 0;
                a = DAT_00C4BD64;
            }
        }
        Object** p = a->data;
        a->data = 0;
        unsigned n = a->capacity;
        a->capacity = 0;
        a->size = 0;
        OC3Ent::Face::FxFree(p, n * 4);
    }
}

