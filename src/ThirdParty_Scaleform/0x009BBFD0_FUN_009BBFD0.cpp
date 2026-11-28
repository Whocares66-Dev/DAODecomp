class GASMovieClipLoader
{
  public:
    GASMovieClipLoader(int arg);
};
inline void *operator new(unsigned int, void *p)
{
    return p;
}
namespace GMemory
{
void *__stdcall Alloc(unsigned int size);
}
class GASMovieClipLoaderCtorFunction
{
  public:
    GASMovieClipLoader *vfunction13(int arg);
};
// FUNCTION: 0x009BBFD0
GASMovieClipLoader *GASMovieClipLoaderCtorFunction::vfunction13(int arg)
{
    GASMovieClipLoader *p = (GASMovieClipLoader *)GMemory::Alloc(0x34);
    if (p)
    {
        *(unsigned int *)((char *)p + 4) = 0x56471e89;
        *(unsigned int *)((char *)p + 8) = 0x9fe1234a;
        return new (p) GASMovieClipLoader(arg);
    }
    return 0;
}
