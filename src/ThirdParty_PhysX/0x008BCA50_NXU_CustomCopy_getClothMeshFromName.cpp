#ifndef WIN32
#define WIN32
#endif
#include <NxPhysics.h>
#include <string.h>
namespace NXU
{
struct ClothEntry
{
    int pad0[10];
    const char *name;
    int pad2c[11];
    NxClothMesh *mesh;
};
struct Collection
{
    int pad0[28];
    ClothEntry **first;
    ClothEntry **volatile last;
};
class CustomCopy
{
  public:
    Collection *collection;
    NxClothMesh *getClothMeshFromName(const char *name);
};
} // namespace NXU
// FUNCTION: 0x008BCA50
NxClothMesh *NXU::CustomCopy::getClothMeshFromName(const char *name)
{
    NxClothMesh *result = 0;
    Collection *c = collection;
    if (c && name)
    {
        unsigned int i = 0;
        if (i < (unsigned int)(c->last - c->first))
        {
            ClothEntry **p = *(ClothEntry * *volatile *)&c->first;
            do
            {
                ClothEntry *entry = *p;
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
