#include <new>
namespace GMemory { void* __stdcall Alloc(unsigned); }
class Input { public: char pad[0x78]; };
class GASPointObject;
class GASValue { public: unsigned char type; int pad[3]; void FUN_00983360(); void FUN_00982A50(const char*); double FUN_00983A20(Input*); int FUN_00983120(Input*); void FUN_00984200(GASPointObject*); };
class State { public: int pad; GASValue* result; char pad8[0x10]; Input* input; int count; char* FUN_00983430(unsigned); };
extern char DAT_00C3FC0C[];
class GASPointObject { public: char pad[8]; struct VTable { void* a; void (__fastcall *release)(GASPointObject*, int); }* vt; GASPointObject(Input*) throw(); void FUN_009C6770(void*, char*); void FUN_009C67D0(Input*, double*); };
void FUN_009C6A80(Input*, int, double*);
class GASPointCtorFunction { public: static void interpolate(State*); };
// FUNCTION: 0x009C7400
void GASPointCtorFunction::interpolate(State* state) {
    void* mem = GMemory::Alloc(0x30);
    GASPointObject* p;
    if (mem) {
        *(unsigned*)((char*)mem + 4) = 0x56471e89;
        *(unsigned*)((char*)mem + 8) = 0x9fe1234a;
        p = new (mem) GASPointObject(state->input);
    } else p = 0;
    bool success = false;
    if (state->count > 2) {
        int a = ((GASValue*)state->FUN_00983430(0))->FUN_00983120(state->input);
        int b = ((GASValue*)state->FUN_00983430(1))->FUN_00983120(state->input);
        GASValue v;
        v.FUN_00982A50(state->FUN_00983430(2));
        if (a && b) {
            double p1[2], p2[2], result[2];
            FUN_009C6A80(state->input, a, p1);
            FUN_009C6A80(state->input, b, p2);
            double t = v.FUN_00983A20(state->input);
            result[0] = (p1[0] - p2[0]) * t + p2[0];
            result[1] = (p1[1] - p2[1]) * t + p2[1];
            p->FUN_009C67D0(state->input, result);
            success = true;
        }
        if (v.type >= 5) v.FUN_00983360();
    }
    if (!success) p->FUN_009C6770((char*)state->input + 0x78, DAT_00C3FC0C);
    state->result->FUN_00984200(p);
    if (p) p->vt->release(p, 0);
}
