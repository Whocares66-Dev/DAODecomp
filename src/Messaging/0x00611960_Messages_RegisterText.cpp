// Supply the assignment declaration omitted by the shared string stub, without changing its layout.
#define buf buf[5]; wstring& operator=(const wstring& other); typedef int StringBufferDeclaration
#include "GUI/InvokeCallbackMessage.h"  // verified class header (tools/adopt.py)
#undef buf

namespace stdext {
template<class K, class V>
class hash_map {
public:
    V& operator[](const K& key);
};
}

unsigned int Crc32Wide(void* data, int length);

class MessageFactoryRegistry {
public:
    class MessageFactoryEntry {
    public:
        void* unk0;
        std::wstring name;
        int namePadding[2];
        int unk1C;
        MessageFactoryEntry(void* f, const std::wstring& n) : unk0(f), name(n), unk1C(0) {}
        ~MessageFactoryEntry();
    };

    stdext::hash_map<unsigned int, MessageFactoryEntry> factoryMap;
    template<class T> void RegisterText(const std::wstring& name);
};



// FUNCTION: 0x00611960
template<class T>
void MessageFactoryRegistry::RegisterText(const std::wstring& name)
{
    const int* words = reinterpret_cast<const int*>(&name);
    int len = words[5];
    const void* data = (static_cast<unsigned int>(words[6]) >= 8) ? (const void*)words[1] : (const void*)&words[1];
    unsigned int key = Crc32Wide((void*)data, len);
    MessageFactoryEntry entry((void*)T::Create, name);
    MessageFactoryEntry& slot = factoryMap[key];
    slot.unk0 = entry.unk0;
    slot.name = entry.name;
    slot.unk1C = entry.unk1C;
}

template void MessageFactoryRegistry::RegisterText<GUI::InvokeCallbackMessage>(const std::wstring& name);




