class GASMovieClipObject
{
  public:
    char pad0[16];
    void **unk10;
};
class GFxSprite
{
  public:
    GASMovieClipObject *FUN_0096CFA0();
    void *FUN_0097ED00(unsigned *);
    bool FUN_0096D5B0(int, unsigned *, int, int);
};
extern bool FUN_0097BA20(unsigned *, int);
__forceinline bool Resolve(GFxSprite *sprite, unsigned *b, int c)
{
    void *value = sprite->FUN_0097ED00(b);
    typedef bool(__thiscall * Method)(GFxSprite *, void *, int, int);
    return ((Method *)(*(void ***)sprite))[0x3c](sprite, value, c, 0);
}
// Resolves a property on the sprite before forwarding it to the movie clip.
// FUNCTION: 0x0096D5B0
bool GFxSprite::FUN_0096D5B0(int a, unsigned *b, int c, int d)
{
    if (FUN_0097BA20(b, 0))
    {
        if (Resolve((GFxSprite *)((char *)this - 0x6c), b, c))
            return true;
    }
    GASMovieClipObject *&clip = *(GASMovieClipObject **)((char *)this + 0x144);
    if (!clip && !((GFxSprite *)((char *)this - 0x6c))->FUN_0096CFA0())
        return false;
    void *iface = &clip->unk10;
    typedef bool(__thiscall * Forward)(void *, int, unsigned *, int, int);
    return ((Forward *)clip->unk10)[12](iface, a, b, c, d);
}
