#include "GRefCountBaseImpl.h"  // verified class header (tools/adopt.py)
#include "GASObjectInterface.h" // verified class header (tools/adopt.py)

class GASMovieClipObject : public GASObjectInterface
{
  public:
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
    void vfunction13(int *, void *, void *, void *) throw();
};

template <class T, class E> class GASPrototype : public GRefCountBaseImpl, public T
{
  public:
    GASPrototype(int *, int, int);
    virtual ~GASPrototype() throw();
};
class GASMovieClipProto : public GASPrototype<GASMovieClipObject, GASEnvironment>
{
  public:
    GASMovieClipProto(int *, int, int);
    void FUN_0096A330(int *, void *, int) throw();
    virtual void vf2();
};
extern int DAT_00B4D310;

inline void ReleaseValue(GASValue &value) throw()
{
    value.FUN_00983360();
}
// FUNCTION: 0x0096D660
GASMovieClipProto::GASMovieClipProto(int *env, int a, int b)
    : GASPrototype<GASMovieClipObject, GASEnvironment>(env, a, b)
{
    FUN_0096A330(env, &DAT_00B4D310, a);
    GASValue value;
    *(char *)&b = 3;
    value.type = 2;
    *(char *)&value.data0 = 1;
    GASMovieClipObject::vfunction13(env, (char *)*env + 0x1d4, &value, &b);
    if (value.type >= 5)
        ReleaseValue(value);
}
