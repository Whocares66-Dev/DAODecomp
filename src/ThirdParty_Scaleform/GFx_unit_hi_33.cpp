#include <windows.h>
#include <new>
#include "GASEnvironment.h" // verified class header (tools/adopt.py)
// This header carries a separate, minimal environment declaration.
namespace ObjectInterfaceHeader
{
#include "GASObjectInterface.h"
}
using ObjectInterfaceHeader::GASObjectInterface;
using ObjectInterfaceHeader::GASValue;
struct GMemoryOperations : GMemory
{
    static void *__stdcall Alloc(unsigned);
};
class RefObj
{
  public:
    char *text;
    int a, b, refs;
    void FUN_009802B0();
};
class Object
{
  public:
    void *node;
    Object *FUN_0090F2A0(const char *);
};
class Table
{
  public:
    int *FUN_009BB230(void *);
};
struct GASValueOperations : GASValue
{
    int *FUN_00983980(int *, GASEnvironment *, int) const;
    void FUN_00984200(void *);
};
struct GASObjectInterfaceOperations : GASObjectInterface
{
    bool FUN_00920270(void *, const char *, GASValue *);
};
struct TypeVTable
{
    void *vf0;
    void *vf1;
    int(__thiscall *vf2)(GASObjectInterface *);
};
struct VTable
{
    void *p;
    void(__fastcall *release)(void *, void *);
};
class GASObject
{
  public:
    int a, b;
    VTable *vtable;
    char pad[0x24];
    GASObject(GASEnvironment *) throw();
    static void *operator new(unsigned n) throw()
    {
        void *p = GMemoryOperations::Alloc(n);
        if (p)
        {
            ((int *)p)[1] = 0x56471e89;
            ((unsigned *)p)[2] = 0x9fe1234a;
        }
        return p;
    }
};
class GASMovieClipLoader
{
  public:
    char pad[0x30];
    Table table;
};
class ProgressArgs
{
  public:
    int pad;
    GASValue *result;
    GASObjectInterface *object;
    int pad2[3];
    GASEnvironment *env;
    int nargs;
    char *FUN_00983430(unsigned);
};
class GASMovieClipLoaderProto
{
  public:
    static void getProgress(ProgressArgs *);
};
// From src/ThirdParty_Scaleform/0x009BB590_GASMovieClipLoaderProto_getProgress.cpp
// FUNCTION: 0x009BB590
void GASMovieClipLoaderProto::getProgress(ProgressArgs *state)
{
    if (state->nargs >= 1)
    {
        GASValue *result = state->result;
        result->FUN_00983360();
        result->type = 0;
        if ((*(TypeVTable **)state->object)->vf2(state->object) == 0x19)
        {
            GASMovieClipLoader *loader = state->object ? (GASMovieClipLoader *)((char *)state->object - 0x10) : 0;
            GASObject *obj = new GASObject(state->env);
            RefObj *temp;
            ((GASValueOperations *)state->FUN_00983430(0))->FUN_00983980((int *)&temp, state->env, -1);
            Object key;
            key.FUN_0090F2A0(temp->text);
            int *progress = loader->table.FUN_009BB230(&key);
            void *p = key.node;
            if (InterlockedExchangeAdd((LONG *)((char *)p + 8), -1) - 1 == 0)
                GMemory::Free(p);
            if (progress)
            {
                GASValue v;
                v.data0 = progress[0];
                v.type = 4;
                ((GASObjectInterfaceOperations *)((char *)obj + 0x10))
                    ->FUN_00920270((char *)state->env + 0x78, "bytesLoaded", &v);
                if (v.type >= 5)
                    v.FUN_00983360();
                GASValue w;
                w.data0 = progress[1];
                w.type = 4;
                ((GASObjectInterfaceOperations *)((char *)obj + 0x10))
                    ->FUN_00920270((char *)state->env + 0x78, "bytesTotal", &w);
                if (w.type >= 5)
                    w.FUN_00983360();
            }
            ((GASValueOperations *)state->result)->FUN_00984200(obj);
            RefObj *ref = temp;
            --ref->refs;
            if (!ref->refs)
                ref->FUN_009802B0();
            if (obj)
                obj->vtable->release(obj, 0);
        }
    }
}

extern int DAT_C3FC3C;
class GFxVertexInterface
{
  public:
    static int vftable;
};

// From src/ThirdParty_Scaleform/0x00AD9270_FUN_00AD9270.cpp
// FUNCTION: 0x00AD9270
void FUN_00AD9270()
{
    DAT_C3FC3C = (int)&GFxVertexInterface::vftable;
}
