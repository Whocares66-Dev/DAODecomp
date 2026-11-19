#include <string.h>

unsigned int Crc32(const unsigned char* data, unsigned int len);  // 0x004CA960

namespace Core {
template <class K, class V>
struct Map {
    V* MapFindValue(const K* key);
};
}

class GuiCommands {
public:
    char pad0[0x14];
    Core::Map<unsigned int, void*> externalInterfaceCommands;
    void DispatchExternalInterface(int value, char* name, int a3, int a4);
};

// FUNCTION: 0x0051F640
void GuiCommands::DispatchExternalInterface(int value, char* name, int a3, int a4) {
    unsigned int key = Crc32((const unsigned char*)name, strlen(name));
    void** slot = externalInterfaceCommands.MapFindValue(&key);
    if (*slot != 0) {
        ((void (__cdecl*)(int, int, int))*slot)(value, a3, a4);
    }
}
