namespace GMemory
{
void __stdcall Free(void *);
}
struct FUN_009D0C90
{
    void Dispose();
};
struct Holder;
struct Buffer;
class GFxGlyphRasterCache;
void __fastcall FUN_009DEF50(GFxGlyphRasterCache *);
void __fastcall FUN_009D78F0(Holder *);
void __fastcall FUN_009DD130(Buffer *);
void __fastcall FUN_009DD1E0(Buffer *);
struct GTexture
{
    struct ChangeHandler
    {
        virtual ~ChangeHandler()
        {
        }
        char pad[0x10];
    };
};
struct Entry
{
    void *pad[2];
    void(__fastcall **vtable)(Entry *, int);
};
class GFxGlyphRasterCache
{
  public:
    ~GFxGlyphRasterCache();
    char data[0x7ac];
};
// Releases the object's owned buffers and embedded resources.
// FUNCTION: 0x009DFED0
GFxGlyphRasterCache::~GFxGlyphRasterCache()
{
    char *p = (char *)this;
    FUN_009DEF50(this);
    FUN_009D78F0((Holder *)(p + 0x7a8));
    if (*(void **)(p + 0x7a4))
        GMemory::Free(*(void **)(p + 0x7a4));
    FUN_009DD1E0((Buffer *)(p + 0x78c));
    FUN_009DD130((Buffer *)(p + 0x748));
    if (*(void **)(p + 0x710))
        GMemory::Free(*(void **)(p + 0x710));
    if (*(void **)(p + 0x704))
        GMemory::Free(*(void **)(p + 0x704));
    ((FUN_009D0C90 *)(p + 0x6e8))->Dispose();
    if (*(void **)(p + 0x6e4))
        GMemory::Free(*(void **)(p + 0x6e4));
    ((FUN_009D0C90 *)(p + 0x6c8))->Dispose();
    ((FUN_009D0C90 *)(p + 0x6b4))->Dispose();
    if (*(void **)(p + 0x37c))
        GMemory::Free(*(void **)(p + 0x37c));
    if (*(void **)(p + 0x370))
        GMemory::Free(*(void **)(p + 0x370));
    ((FUN_009D0C90 *)(p + 0x354))->Dispose();
    if (*(void **)(p + 0x350))
        GMemory::Free(*(void **)(p + 0x350));
    ((FUN_009D0C90 *)(p + 0x30c))->Dispose();
    ((FUN_009D0C90 *)(p + 0x2f8))->Dispose();
    if (*(void **)(p + 0x2ec))
        GMemory::Free(*(void **)(p + 0x2ec));
    if (*(void **)(p + 0x2e0))
        GMemory::Free(*(void **)(p + 0x2e0));
    Entry *e = *(Entry **)(p + 0x2d4);
    if (e)
        e->vtable[1](e, 0);
    e = *(Entry **)(p + 0x2bc);
    if (e)
        e->vtable[1](e, 0);
    int i = 31;
    GTexture::ChangeHandler *h = (GTexture::ChangeHandler *)(p + 0x2c0);
    do
    {
        --h;
        --i;
        h->GTexture::ChangeHandler::~ChangeHandler();
    } while (i >= 0);
    if (*(void **)(p + 0x38))
        GMemory::Free(*(void **)(p + 0x38));
    ((FUN_009D0C90 *)(p + 0x1c))->Dispose();
}
