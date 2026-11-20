#include <math.h>
struct Obj78 { char pad[0x238]; int unk238; };
struct Ctx { char pad[0x78]; Obj78* p78; };
#pragma pack(push,4)
struct Val { unsigned char type; double number; int pad; void FUN_00983360(); void FUN_00983480(Val*); };
#pragma pack(pop)
struct Holder { void Run(Ctx*, double*); };
struct GASObject { bool FUN_009C7860(Ctx*, int*, Val*); };
struct GASPointObject : GASObject { bool FUN_009C6F00(Ctx*, int*, Val*); };

// Computes the point length for the matching property, otherwise delegates to GASObject.
// FUNCTION: 0x009C6F00
bool GASPointObject::FUN_009C6F00(Ctx* c, int* key, Val* output)
{
    if (*key == c->p78->unk238) {
        double xy[2];
        ((Holder*)((char*)this - 0x10))->Run(c, xy);
        Val v;
        v.type = 3;
        v.number = sqrt(xy[1] * xy[1] + xy[0] * xy[0]);
        output->FUN_00983480(&v);
        if (v.type >= 5) v.FUN_00983360();
        return true;
    }
    return GASObject::FUN_009C7860(c, key, output);
}


