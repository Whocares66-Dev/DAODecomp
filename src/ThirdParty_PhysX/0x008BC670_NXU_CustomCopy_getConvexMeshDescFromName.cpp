#include <string.h>
namespace NXU {
struct ConvexEntry { const char* name; };
struct Collection { int pad0[12]; ConvexEntry** first; ConvexEntry** volatile last; };
class CustomCopy { public: Collection* collection; ConvexEntry* getConvexMeshDescFromName(const char* name); };
}
// FUNCTION: 0x008BC670
NXU::ConvexEntry* NXU::CustomCopy::getConvexMeshDescFromName(const char* name)
{
    ConvexEntry* result = 0;
    Collection* c = collection;
    if (c && name) {
        unsigned int i = 0;
        if (i < (unsigned int)(c->last - c->first)) {
            ConvexEntry** p = *(ConvexEntry** volatile*)&c->first;
            do {
                ConvexEntry* entry = *p;
                if (strcmp(entry->name, name) == 0) { result = entry; break; }
                ++i; ++p;
            } while (i < (unsigned int)(c->last - c->first));
        }
    }
    return result;
}
