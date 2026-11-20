struct FxTmp { volatile int a, b, c; void FUN_00A08C90(void* p); };
namespace OC3Ent { namespace Face { void FxFree(void* p, unsigned size); } }
struct Wrapper { int pad0[2]; int kind; int pad0c[2]; FxTmp* data; void FUN_00A13350(void* p); };

// Replaces the stored three-word value and frees its previous allocation when the type is 3.
// FUNCTION: 0x00A13350
void Wrapper::FUN_00A13350(void* p)
{
    if (kind == 3) {
        FxTmp* d = data;
        FxTmp local;
        local.FUN_00A08C90(p);
        int old = d->a;
        int a = local.a;
        int b = local.b;
        d->a = a;
        int size = d->b;
        d->b = b;
        d->c = local.c;
        OC3Ent::Face::FxFree((void*)old, size);
    }
}




