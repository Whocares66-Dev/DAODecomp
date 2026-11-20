#include <windows.h>
#include <stddef.h>
class GRefCountedObject { public: void AddRef(); };
class GFxFontData {
public:
    int pad0[10];
    GRefCountedObject** entries;
    unsigned count;
    GRefCountedObject* Get(unsigned index, unsigned unused);
};
// FUNCTION: 0x0095E3A0
GRefCountedObject* GFxFontData::Get(unsigned index, unsigned unused)
{
    if (index < count) {
        GRefCountedObject* result = entries[index];
        if (result) result->AddRef();
        return result;
    }
    return 0;
}
