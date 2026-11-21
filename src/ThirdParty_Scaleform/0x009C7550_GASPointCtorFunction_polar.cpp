#include <new>
#include <math.h>
namespace GMemory { void* __stdcall Alloc(unsigned); }
class Input { public: char pad[0x78]; };
class GASPointObject;
class GASValue { public: unsigned char type; int pad[3]; void FUN_00983360(); void FUN_00982A50(const char*); double FUN_00983A20(Input*); void FUN_00984200(GASPointObject*); };
class State { public: int pad; GASValue* result; char pad8[0x10]; Input* input; int count; char* FUN_00983430(unsigned); };


extern char DAT_00C3FC0C[];
class GASPointObject { public: char pad[8]; struct VTable { void* a; void (__fastcall *release)(GASPointObject*, int); }* vt; GASPointObject(Input*) throw(); void FUN_009C6770(void*, char*); void FUN_009C67D0(Input*, double*); };
class GASPointCtorFunction { public: static void polar(State*); };
// FUNCTION: 0x009C7550
void GASPointCtorFunction::polar(State* state) {
    void* mem = GMemory::Alloc(0x30);
    GASPointObject* p;
    if (mem) {
        *(unsigned*)((char*)mem + 4) = 0x56471e89;
        *(unsigned*)((char*)mem + 8) = 0x9fe1234a;
        p = new (mem) GASPointObject(state->input);
    } else { p = 0;
    }
    if (state->count > 1) {
        GASValue a, b;
        a.FUN_00982A50(state->FUN_00983430(0));
        b.FUN_00982A50(state->FUN_00983430(1));
        double radius = a.FUN_00983A20(state->input);
        double angle = b.FUN_00983A20(state->input);
        double xy[2];
        xy[0] = cos(angle) * radius;
        xy[1] = sin(angle) * radius;
        p->FUN_009C67D0(state->input, xy);
        if (b.type >= 5) b.FUN_00983360();
        if (a.type >= 5) a.FUN_00983360();
    } else {
        p->FUN_009C6770((char*)state->input + 0x78, DAT_00C3FC0C);
    }
    state->result->FUN_00984200(p);
    if (p) p->vt->release(p, 0);
}


