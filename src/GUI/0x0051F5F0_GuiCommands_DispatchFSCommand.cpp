#include <string.h>
unsigned int Crc32(const unsigned char* data, unsigned int len);
namespace Core {
template <class K, class V> struct Map { V* MapFindValue(const K* key); };
}
class GuiCommands {
public:
    Core::Map<unsigned int, void*> fsCommands;
    void DispatchFSCommand(void* id, char* name, int arg);
};
// FUNCTION: 0x0051F5F0
void GuiCommands::DispatchFSCommand(void* id, char* name, int arg) {
    unsigned int key = Crc32((const unsigned char*)name, strlen(name));
    void** slot = fsCommands.MapFindValue(&key);
    if (*slot != 0) ((void (*)(void*, int))*slot)(id, arg);
}
