#include "GASObjectInterface.h" // verified class header (tools/adopt.py)
template <class T> class GRefCountBase
{
  public:
    virtual ~GRefCountBase() throw();
    int pad[3];
};
class GASObject : public GRefCountBase<GASObject>, public GASObjectInterface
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
    int pad2[6];
    volatile int unk30;
    GASObject(int) throw();
};
class GASMovieClipLoader : public GASObject
{
  public:
    virtual ~GASMovieClipLoader() throw();
    GASMovieClipLoader(int) throw();
    void FUN_009BAD80(int);
};
// FUNCTION: 0x009BBCD0
GASMovieClipLoader::GASMovieClipLoader(int arg) throw() : GASObject(0)
{
    unk30 = 0;
    FUN_009BAD80(arg);
}
