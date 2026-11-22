#define State GASEnvironmentState
#define GFxLogConstants GASEnvironmentLogConstants
#define GFxLogBase GASEnvironmentLogBase
#include "GASEnvironment.h"  // verified class header (tools/adopt.py)
#undef GFxLogBase
#undef GFxLogConstants
#undef State
#include "GASFnCall.h"  // verified class header (tools/adopt.py)
class RefObj { public: int pad[3]; int refs; void FUN_009802B0(); };
class Clip;
struct ClipVtable { void (__thiscall *addref)(Clip*); void (__fastcall *release)(Clip*, void*); };
class Clip { public: int pad[2]; ClipVtable* vtable; };
Clip* __fastcall FUN_00934930(GASEnvironment*, void*, int*, int);
char* __fastcall FUN_00983430(GASFnCall*, void*, unsigned);
int __fastcall FUN_00982CA0(RefThingCtor*, void*, char*);
int* __fastcall FUN_00983980(const GASValue*, void*, int*, GASEnvironment*, int);
class Loader { public: void FUN_00955770(Clip*, const char*, int, int); };
Loader* __fastcall FUN_00930D10(GASEnvironment*);
class GASMovieClipLoaderProto { public: static void unloadClip(GASFnCall*); };
// FUNCTION: 0x009BB000
void GASMovieClipLoaderProto::unloadClip(GASFnCall* state) {
    Value* result = (Value*)state->unk04;
    result->FUN_00983360();
    result->type = 2;
    result->pad[3] = 0;
    if (state->unk1C >= 1) {
        Clip* clip;
        if (*((char* (__thiscall *)(GASFnCall*, unsigned))FUN_00983430)(state, 0) == 7) {
            clip = (Clip*)((int (__thiscall *)(RefThingCtor*, char*))FUN_00982CA0)((RefThingCtor*)((char* (__thiscall *)(GASFnCall*, unsigned))FUN_00983430)(state, 0), (char*)state->unk18);
            if (!clip) return;
            clip->vtable->addref(clip);
        } else {
            RefObj* temp;
            clip = ((Clip* (__thiscall *)(GASEnvironment*, int*, int))FUN_00934930)((GASEnvironment*)state->unk18, ((int* (__thiscall *)(const GASValue*, int*, GASEnvironment*, int))FUN_00983980)((GASValue*)((char* (__thiscall *)(GASFnCall*, unsigned))FUN_00983430)(state, 0), (int*)&temp, (GASEnvironment*)state->unk18, -1), 0);
            if (clip) clip->vtable->addref(clip);
            RefObj* obj = temp; --obj->refs; if (obj->refs == 0) obj->FUN_009802B0();
        }
        if (clip) {
            FUN_00930D10((GASEnvironment*)state->unk18)->FUN_00955770(clip, "", 0, 0);
            result = (Value*)state->unk04;
            result->FUN_00983360();
            result->type = 2;
            result->pad[3] = 1;
            clip->vtable->release(clip, 0);
        }
    }
}


