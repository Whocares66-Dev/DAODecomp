#ifndef WIN32
#define WIN32
#endif
#include <NxPhysics.h>
#include <string.h>
namespace NXU
{
struct ConvexEntry
{
    const char *name;
    int pad4[15];
    NxConvexMesh *mesh;
};
struct Collection
{
    int pad0[12];
    ConvexEntry **first;
    ConvexEntry **volatile last;
};
void reportWarning(const char *, ...);
class CustomCopy
{
  public:
    Collection *collection;
    NxConvexMesh *getConvexMeshFromName(const char *name);
};
} // namespace NXU
// FUNCTION: 0x008BC5C0
NxConvexMesh *NXU::CustomCopy::getConvexMeshFromName(const char *name)
{
    NxConvexMesh *result = 0;
    Collection *c = collection;
    if (c && name)
    {
        unsigned int i = 0;
        if (i < (unsigned int)(c->last - c->first))
        {
            ConvexEntry **p = *(ConvexEntry * *volatile *)&c->first;
            do
            {
                ConvexEntry *entry = *p;
                if (strcmp(entry->name, name) == 0)
                {
                    NxConvexMesh *mesh = entry->mesh;
                    if (!mesh)
                        reportWarning("ConvexMesh %s was not successfully created.", name);
                    result = mesh;
                    break;
                }
                ++i;
                ++p;
            } while (i < (unsigned int)(c->last - c->first));
        }
    }
    return result;
}
