#include "GASEnvironment.h"  // verified class header (tools/adopt.py)
class RefObj { public: int pad[3]; int refs; void FUN_009802B0(); };
class GASValue { public: unsigned char type; char pad[3]; unsigned char value; void FUN_00983360(); int* FUN_00983980(int*, GASEnvironment*, int) const; };
class RefThingCtor { public: int FUN_00982CA0(char*); };
class Clip;
struct ClipVtable { void (__thiscall *addref)(Clip*); void (__fastcall *release)(Clip*, void*); };
class Clip { public: int pad[2]; ClipVtable* vtable; };
Clip* __fastcall FUN_00934930(GASEnvironment*, void*, int*, int);
class GASFnCall { public: int pad0; GASValue* result; int pad[4]; GASEnvironment* env; int nargs; char* FUN_00983430(unsigned); };
char* __fastcall FUN_00983430(GASFnCall*, void*, unsigned);
class Loader { public: void FUN_00955770(Clip*, const char*, int, int); };
Loader* __fastcall FUN_00930D10(GASEnvironment*);
class GASMovieClipLoaderProto { public: static void unloadClip(GASFnCall*); };
// FUNCTION: 0x009BB000
void GASMovieClipLoaderProto::unloadClip(GASFnCall* state) {
    GASValue* result = state->result;
    result->FUN_00983360();
    result->type = 2;
    result->value = 0;
    if (state->nargs >= 1) {
        Clip* clip;
        if (*state->FUN_00983430(0) == 7) {
            clip = (Clip*)((RefThingCtor*)state->FUN_00983430(0))->FUN_00982CA0((char*)state->env);
            if (!clip) return;
            clip->vtable->addref(clip);
        } else {
            RefObj* temp;
            clip = ((Clip* (__thiscall *)(GASEnvironment*, int*, int))FUN_00934930)(state->env, ((GASValue*)state->FUN_00983430(0))->FUN_00983980((int*)&temp, state->env, -1), 0);
            if (clip) clip->vtable->addref(clip);
            RefObj* obj = temp; --obj->refs; if (obj->refs == 0) obj->FUN_009802B0();
        }
        if (clip) {
            FUN_00930D10(state->env)->FUN_00955770(clip, "", 0, 0);
            result = state->result;
            result->FUN_00983360();
            result->type = 2;
            result->value = 1;
            clip->vtable->release(clip, 0);
        }
    }
}


