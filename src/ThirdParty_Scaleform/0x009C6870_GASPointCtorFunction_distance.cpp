#include <math.h>
#include "GASObjectInterface.h"
#include "GRefCountBaseImpl.h"
class GASNumberCtorFunction { public: static double NaN(); };
class Input;
class Output { public: int pad[4]; int iface; };
#pragma pack(push,4)
class Value {
public:
    unsigned char type;
    double number;
    int pad;
    void FUN_00983360();
    void FUN_00982A50(const Value*);
    Output* FUN_00983120(Input*);
    double FUN_00983A20(Input*);
    void FUN_0092FA60(Input*, Value*);
    void FUN_0092FAB0(Input*, Value*);
    void FUN_009842C0(Input*, Value*);
};
struct Thing { unsigned char type; double number; int pad; Thing() { type = 0; } };
#pragma pack(pop)
typedef void (__thiscall *Callback)(Value*);
void __stdcall FUN_00416DA0(Thing*, int, int, Callback);
void __fastcall FUN_0091F990(Value* p) { if (p->type >= 5) p->FUN_00983360(); }
class State { public: int pad; Value* result; int pad8[4]; Input* input; int count; char* FUN_00983430(unsigned); };
void FUN_009C66E0(Input*, Output*, Thing*);
class GASPointCtorFunction { public: static void distance(State*); };
// FUNCTION: 0x009C6870
void GASPointCtorFunction::distance(State* state) {
    double nan = GASNumberCtorFunction::NaN();
    Value* result = state->result;
    if (result->type >= 5) result->FUN_00983360();
    result->type = 3;
    result->number = nan;
    if (state->count > 1) {
        Output* a = ((Value*)state->FUN_00983430(0))->FUN_00983120(state->input);
        Output* b = ((Value*)state->FUN_00983430(1))->FUN_00983120(state->input);
        if (a && b) {
            if (((int (__thiscall *)(GASObjectInterface*))(*(void***)&a->iface)[2])((GASObjectInterface*)&a->iface) != 0x10 &&
                ((int (__thiscall *)(GASObjectInterface*))(*(void***)&b->iface)[2])((GASObjectInterface*)&b->iface) != 0x10) {
                Value* r = state->result;
                r->FUN_00983360();
                r->type = 0;
                return;
            }
            Thing p[2], q[2];
            FUN_009C66E0(state->input, a, p);
            FUN_009C66E0(state->input, b, q);
            Value x; x.FUN_00982A50((Value*)&q[0]);
            x.FUN_0092FA60(state->input, (Value*)&p[0]);
            x.FUN_0092FAB0(state->input, &x);
            Value y; y.FUN_00982A50((Value*)&q[1]);
            y.FUN_0092FA60(state->input, (Value*)&p[1]);
            y.FUN_0092FAB0(state->input, &y);
            x.FUN_009842C0(state->input, &y);
            Value tmp; tmp.number = sqrt(x.FUN_00983A20(state->input)); tmp.type = 3;
            double v = tmp.FUN_00983A20(state->input);
            if (tmp.type >= 5) tmp.FUN_00983360();
            Value* r = state->result;
            if (r->type >= 5) r->FUN_00983360();
            r->type = 3; r->number = v;
            if (y.type >= 5) y.FUN_00983360();
            if (x.type >= 5) x.FUN_00983360();
            FUN_00416DA0(q, 16, 2, (Callback)FUN_0091F990);
            FUN_00416DA0(p, 16, 2, (Callback)FUN_0091F990);
        }
    }
}
