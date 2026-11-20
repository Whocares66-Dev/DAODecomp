#include <string.h>

void operator delete(void* p);  // 0x004136C0

namespace std {
struct string {
    int pad0;
    int bufOrPtr[4];
    unsigned int size;
    unsigned int cap;
    const char* c_str() const {
        return cap >= 16 ? *(const char**)&bufOrPtr[0] : (const char*)&bufOrPtr[0];
    }
    ~string() {
        if (cap >= 16) {
            operator delete(*(void**)&bufOrPtr[0]);
        }
        cap = 15;
        size = 0;
        *(char*)&bufOrPtr[0] = 0;
    }
};
}

unsigned int Crc32(const unsigned char* data, unsigned int len);  // 0x004CA960

namespace Core {
template <class K, class V>
struct Map {
    V& operator[](const K* key);
};
}

namespace std { class wstring {
public:
    std::string FUN_004C3AE0();
    char pad0[0x14];
    unsigned int length;
}; }

__forceinline unsigned int HashString(const std::string& s, std::wstring* name) {
    unsigned int len = name->length;
    const char* data = s.c_str();
    return Crc32((const unsigned char*)data, len);
}

class GuiCommands {
public:
    char pad0[0x14];
    Core::Map<unsigned int, void*> externalInterfaceCommands;
    void RegisterFSCommand(volatile unsigned int id, void* handler);
};

// FUNCTION: 0x005201C0
void GuiCommands::RegisterFSCommand(volatile unsigned int id, void* handler) {
    std::wstring* name = (std::wstring*)id;
    id = HashString(name->FUN_004C3AE0(), name);
    void*& slot = reinterpret_cast<Core::Map<unsigned int, void*>*>(this)->operator[]((const unsigned int*)&id);
    slot = handler;
}
