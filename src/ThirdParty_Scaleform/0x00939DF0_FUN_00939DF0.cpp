#include "GRefCountBaseImpl.h"  // verified class header (tools/adopt.py)
#include "GASObjectInterface.h" // verified class header (tools/adopt.py)

class GASObject : public GRefCountBaseImpl, public GASObjectInterface
{
  public:
    int pad[6];
    GASObject(int) throw();
};
class GASStringContext;
struct RefVTable
{
    void(__fastcall *unused)(void *, int);
    void(__fastcall *release)(void *, int);
};
struct RefObject
{
    int pad[2];
    RefVTable *vtable;
};
struct ClipState
{
    int unk30, unk34;
    __forceinline ClipState() : unk30(0), unk34(0)
    {
    }
};
class GASMovieClipObject : public GASObject
{
  public:
    virtual ~GASMovieClipObject() throw();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual bool vf13(GASEnvironment *, char *, GASValue *);
    virtual void vf15();
    ClipState state;
    GASMovieClipObject(GASStringContext *) throw();
    void vfunction16(GASStringContext *, GASObject *);
};
struct GASStringContext
{
    int pad[30];
    void *unk78;
};
void __fastcall FUN_00965B00(void *);
void __fastcall FUN_00939640(void *, void *, GASObject **, int);
// Constructs an object and initializes its prototype from the string context.
// FUNCTION: 0x00939DF0
GASMovieClipObject::GASMovieClipObject(GASStringContext *context) throw() : GASObject(0)
{

    FUN_00965B00(this);
    GASStringContext *p = (GASStringContext *)&context->unk78;
    ((void(__thiscall *)(void *, GASObject **, int))FUN_00939640)(context->unk78, (GASObject **)&context, 6);
    GASObject *object = (GASObject *)context;
    ((GASMovieClipObject *)((char *)this + 0x10))->GASMovieClipObject::vfunction16(p, object);
    if (object)
        ((RefObject *)object)->vtable->release(object, 0);
}
