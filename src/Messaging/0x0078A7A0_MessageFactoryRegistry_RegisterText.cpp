#include <windows.h>
#include "RimLoadedMessage.h"  // verified class header (tools/adopt.py)
#include "VC8StringOperations.h"

unsigned int Crc32Wide(void* data, int length);

namespace Messages {
class MessageFactoryEntry {
public:
    void* (*create)();
    // The registry uses the older 28-byte string representation.
    // Keep its storage size while using the shared declaration for operations.
    struct NameStorage {
        int words[7];
        __forceinline operator std::wstring&() { return *(std::wstring*)words; }
    } name;
    int flag;
    MessageFactoryEntry(void* (*c)(), const std::wstring& n);
    ~MessageFactoryEntry();
};
}

// This placement form has no allocation to release if construction throws.
__forceinline void* operator new(size_t, Messages::MessageFactoryEntry::NameStorage* storage) throw() {
    return storage;
}
__forceinline Messages::MessageFactoryEntry::MessageFactoryEntry(void* (*c)(), const std::wstring& n) : create(c) {
    new (&name) std::wstring(n);
    flag = 0;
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

// FUNCTION: 0x0078A7A0
template<class T> void MessageFactoryRegistry::RegisterText(const std::wstring& name)
{
    int len = *(const int*)((const char*)&name + 0x14);
    const void* data = (*(const unsigned int*)((const char*)&name + 0x18) >= 8) ? *(const void* const*)((const char*)&name + 4) : (const void*)((const char*)&name + 4);
    unsigned int key = Crc32Wide((void*)data, len);
    Messages::MessageFactoryEntry entry(T::Create, name);
    Messages::MessageFactoryEntry& slot = entries[key];
    slot.create = entry.create;
    typedef std::wstring& (std::wstring::*AssignmentMember)(const std::wstring&);
    typedef std::wstring& (__thiscall *AssignmentCall)(std::wstring*, const std::wstring&);
    union AssignmentAddress { AssignmentMember member; AssignmentCall call; } assignment;
    assignment.member = &std::wstring::operator=;
    assignment.call(&static_cast<std::wstring&>(slot.name), static_cast<std::wstring&>(entry.name));
    slot.flag = entry.flag;
}

template void MessageFactoryRegistry::RegisterText<RimLoadedMessage>(const std::wstring& name);
