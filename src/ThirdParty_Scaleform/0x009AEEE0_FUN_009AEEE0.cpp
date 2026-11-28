#include "GASObjectInterface.h" // verified class header (tools/adopt.py)
template <class T> class GRefCountBase
{
  public:
    virtual ~GRefCountBase();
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
    int pad[7];
};
class GASMovieClipLoader : public GASObject
{
  public:
    GASMovieClipLoader(int);
    virtual ~GASMovieClipLoader();
};
namespace
{
class LangBarLoader : public GASMovieClipLoader
{
  public:
    int unk34;
    int *unk38;
    LangBarLoader(int, int *, int);
    virtual ~LangBarLoader();
};
// Initializes the loader and its two associated values.
// FUNCTION: 0x009AEEE0
LangBarLoader::LangBarLoader(int a, int *b, int c) : GASMovieClipLoader(c), unk34(a), unk38(b)
{
}
} // namespace
