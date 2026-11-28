#ifndef WIN32
#define WIN32
#endif
#include <NxPhysics.h>
#include <stdlib.h>
#include <new>
namespace NXU
{
const char *getGlobalString(const char *);
struct Buffer
{
    unsigned char *begin;
    unsigned char *end;
    unsigned char *capacity;
    __forceinline void push(unsigned char x)
    {
        if (capacity <= end)
        {
            unsigned int n = (end - begin) * 2 + 2;
            if ((begin == 0 ? 0 : capacity - begin) < n)
            {
                unsigned char *p = (unsigned char *)malloc(n);
                unsigned char *q = p;
                for (unsigned char *s = begin, *last = end; s != last; ++s)
                    *q++ = *s;
                if (begin)
                    free(begin);
                capacity = p + n;
                end += p - begin;
                begin = p;
            }
        }
        *end++ = x;
    }
};
class NxTriangleMeshDesc
{
  public:
    char pad[0x28];
    const char *id;
    const char *user;
    char pad30[0x18];
    unsigned int pmapSize, pmapDensity;
    Buffer pmap;
    char pad5c[0x1c];
    ::NxTriangleMesh *mesh;
    void copyFrom(::NxTriangleMeshDesc &, void *);
};
class NxuPhysicsExport
{
  public:
    void *unk0;
    bool exportTriangleMesh(::NxTriangleMesh *, const char *, const char *, NxTriangleMeshDesc *);
};
} // namespace NXU
// FUNCTION: 0x008C9AE0
bool NXU::NxuPhysicsExport::exportTriangleMesh(::NxTriangleMesh *mesh, const char *user, const char *id,
                                               NXU::NxTriangleMeshDesc *out)
{
    NxPMap pmap;

    struct Wrap
    {
        void *collection;
        int unk;
        ::NxTriangleMeshDesc desc;
        __forceinline Wrap(void *c) : collection(c), unk(0)
        {
        }
    } wrap(unk0);

    mesh->saveToDesc(wrap.desc);
    out->id = getGlobalString(id);
    out->user = getGlobalString(user);
    out->mesh = mesh;
    out->copyFrom(wrap.desc, &wrap.collection);
    pmap.dataSize = mesh->getPMapSize();
    unsigned int density = mesh->getPMapDensity();
    if (pmap.dataSize)
    {
        pmap.data = ::operator new(pmap.dataSize);
        if (mesh->getPMapData(pmap))
        {
            out->pmapDensity = density;
            out->pmapSize = pmap.dataSize;
            NXU::NxTriangleMeshDesc *target = out;
            out = (NXU::NxTriangleMeshDesc *)pmap.data;
            for (unsigned int i = 0; i < pmap.dataSize; ++i)
            {
                unsigned char value = ((unsigned char *)out)[i];
                target->pmap.push(value);
            }
        }
        ::operator delete(pmap.data);
    }
    return true;
}
