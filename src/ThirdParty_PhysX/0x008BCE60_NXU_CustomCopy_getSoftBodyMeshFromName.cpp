#ifndef WIN32
#define WIN32
#endif
#include <NxPhysics.h>
#include <string.h>
namespace NXU
{
struct SoftBodyEntry
{
    const char *name;
    int pad04[18];
    NxSoftBodyMesh *mesh;
};
struct Collection
{
    int pad0[32];
    SoftBodyEntry **first;
    SoftBodyEntry **volatile last;
};
class CustomCopy
{
  public:
    Collection *collection;
    NxSoftBodyMesh *getSoftBodyMeshFromName(const char *name);
};
} // namespace NXU
// FUNCTION: 0x008BCE60
NxSoftBodyMesh *NXU::CustomCopy::getSoftBodyMeshFromName(const char *name)
{
    NxSoftBodyMesh *result = 0;
    Collection *c = collection;
    if (c && name)
    {
        unsigned int i = 0;
        if (i < (unsigned int)(c->last - c->first))
        {
            SoftBodyEntry **p = *(SoftBodyEntry * *volatile *)&c->first;
            do
            {
                SoftBodyEntry *entry = *p;
                if (strcmp(entry->name, name) == 0)
                {
                    result = entry->mesh;
                    break;
                }
                ++i;
                ++p;
            } while (i < (unsigned int)(c->last - c->first));
        }
    }
    return result;
}
