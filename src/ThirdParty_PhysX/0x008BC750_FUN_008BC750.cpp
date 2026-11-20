#include <string.h>
namespace NXU {
typedef struct { int pad0[10]; const char* name; int pad2c[19]; void* value; } Entry;
typedef struct { int pad0[16]; Entry** first; Entry** volatile last; } Collection;
class CustomCopy { public: Collection* collection; void* FUN_008BC750(const char* name); };
}
// Searches collection entries by name and returns the associated value at +0x78.
// FUNCTION: 0x008BC750
void* NXU::CustomCopy::FUN_008BC750(const char* name)
{
    void* result = 0;
    Collection* c = collection;
    if (c && name) {
        unsigned int i = 0;
        if (i < (unsigned int)(c->last - c->first)) {
            Entry** p = *(Entry** volatile*)&c->first;
            do {
                Entry* entry = *p;
                if (strcmp(entry->name, name) == 0) { result = entry->value; break; }
                ++i;
                ++p;
            } while (i < (unsigned int)(c->last - c->first));
        }
    }
    return result;
}
