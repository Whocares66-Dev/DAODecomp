#include <windows.h>

void* operator_new(unsigned int size);

class AppearanceCache {
public:
    class AppearanceEntry {
    public:
        AppearanceEntry();
        char pad0[0xb4];
    };
    AppearanceEntry* CreateEntry();
};

// FUNCTION: 0x0074A320
AppearanceCache::AppearanceEntry* AppearanceCache::CreateEntry()
{
    return new AppearanceEntry();
}
