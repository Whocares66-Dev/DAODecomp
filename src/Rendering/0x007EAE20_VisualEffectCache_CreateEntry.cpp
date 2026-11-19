#include <windows.h>

void* operator_new(unsigned int size);

class VisualEffectCache {
public:
    class VisualEffectEntry {
    public:
        VisualEffectEntry();
        char pad0[0xc4];
    };
    VisualEffectEntry* CreateEntry();
};

// FUNCTION: 0x007EAE20
VisualEffectCache::VisualEffectEntry* VisualEffectCache::CreateEntry()
{
    return new VisualEffectEntry();
}
