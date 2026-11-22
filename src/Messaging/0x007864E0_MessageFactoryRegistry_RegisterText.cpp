#include <new>
#include "SaveGameMessage.h"  // verified class header (tools/adopt.py)



// Bind the missing copy-assignment declaration to its VC8 thiscall symbol.
struct WideStringAssignment {
    void FUN_004c2510(const std::wstring&);
    std::wstring& FUN_004c2ab0(const std::wstring&);
};

unsigned int Crc32Wide(void* data, int length);


namespace Messages {
class MessageFactoryEntry {
public:
    void* (*create)();
    struct NameStorage {
        void* allocator;
        void* buffer;
        int inlineTail[3];
        int length;
        unsigned int capacity;
    };
    NameStorage name;
    int flag;
    __forceinline MessageFactoryEntry(void* (*c)(), const std::wstring& n) : create(c) {
        reinterpret_cast<WideStringAssignment*>(&name)->FUN_004c2510(n);
        flag = 0;
    }
    ~MessageFactoryEntry();
};
}

namespace stdext {
template<class K, class V> class hash_map {
public:
    V& operator[](const K& key);
};
}

class MessageFactoryRegistry {
public:
    stdext::hash_map<unsigned int, Messages::MessageFactoryEntry> entries;
    template<class T> void RegisterText(const std::wstring& name);
};

// FUNCTION: 0x007864E0
template<class T> void MessageFactoryRegistry::RegisterText(const std::wstring& name)
{
    int len = *(const int*)(name.data + 20);
    const void* data = (*(const unsigned int*)(name.data + 24) >= 8) ? *(const void* const*)(name.data + 4) : (const void*)(name.data + 4);
    unsigned int key = Crc32Wide((void*)data, len);
    Messages::MessageFactoryEntry entry(T::Create, name);
    Messages::MessageFactoryEntry& slot = entries[key];
    slot.create = entry.create;
    reinterpret_cast<WideStringAssignment*>(&slot.name)->FUN_004c2ab0(*reinterpret_cast<const std::wstring*>(&entry.name));
    slot.flag = entry.flag;
}

template void MessageFactoryRegistry::RegisterText<SaveGameMessage>(const std::wstring& name);
