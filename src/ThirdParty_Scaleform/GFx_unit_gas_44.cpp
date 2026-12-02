// From src/ThirdParty_Scaleform/0x009AEBC0_FUN_009AEBC0.cpp
class GASMovieClipLoader
{
  public:
    GASMovieClipLoader(int);
    virtual ~GASMovieClipLoader();
    int pad[3];
};
namespace
{
class __declspec(novtable) GASObject
{
  public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void SetMember();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
};
class StatusWindowLoader : public GASMovieClipLoader, public GASObject
{
  public:
    int pad[8];
    int unk34;
    int *unk38;
    StatusWindowLoader(int, int *, int);
};
// FUNCTION: 0x009AEBC0
StatusWindowLoader::StatusWindowLoader(int a, int *b, int c) : GASMovieClipLoader(c), GASObject()
{
    unk34 = a;
    unk38 = b;
}
} // namespace
