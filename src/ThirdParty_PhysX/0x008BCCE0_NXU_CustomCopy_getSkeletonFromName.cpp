#include <string.h>
namespace NXU {
typedef struct { int pad0[10]; const char* name; int pad2c; void* skeleton; } SkeletonEntry;
typedef struct { int pad0[24]; SkeletonEntry** first; SkeletonEntry** volatile last; } Collection;
class CustomCopy { public: Collection* collection; void* getSkeletonFromName(const char* name); };
}
// FUNCTION: 0x008BCCE0
void* NXU::CustomCopy::getSkeletonFromName(const char* name)
{
    void* result = 0;
    Collection* c = collection;
    if (c && name) {
        unsigned int i = 0;
        if (i < (unsigned int)(c->last - c->first)) {
            SkeletonEntry** p = *(SkeletonEntry** volatile*)&c->first;
            do {
                SkeletonEntry* entry = *p;
                if (strcmp(entry->name, name) == 0) { result = entry->skeleton; break; }
                ++i;
                ++p;
            } while (i < (unsigned int)(c->last - c->first));
        }
    }
    return result;
}


