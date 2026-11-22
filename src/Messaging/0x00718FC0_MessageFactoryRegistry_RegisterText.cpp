// FLAGS: /O2 /Ob1 /Oy /GS /EHsc /Gy /GF /MT /GR
#pragma inline_depth(1)
// Candidate for 0x00718FC0 MessageFactoryRegistry::RegisterText<AreaTransitionMessage>.

#include "AreaTransitionMessage.h"  // verified class header (tools/adopt.py)
unsigned int Crc32Wide(void* data, int length);

__forceinline void* operator new(unsigned int, void* p) { return p; }

namespace Messages {
class MessageFactoryEntry {
public:
    void* create;
    int nameStorage[sizeof(std::wstring) / sizeof(int)];
    int flags;
    MessageFactoryEntry(void* c, const std::wstring& n) : create(c) { new (nameStorage) std::wstring(n); flags = 0; }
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

// FUNCTION: 0x00718FC0
template<class T> void MessageFactoryRegistry::RegisterText(const std::wstring& name)
{
    int len = *(const int*)((const unsigned char*)&name + 0x14);
    const void* data = *(const unsigned int*)((const unsigned char*)&name + 0x18) >= 8 ? *(void* const*)((const unsigned char*)&name + 4) : (const void*)((const unsigned char*)&name + 4);
    unsigned int key = Crc32Wide((void*)data, len);
    Messages::MessageFactoryEntry entry(T::Create, name);
    Messages::MessageFactoryEntry& slot = entries[key];
    slot.create = entry.create;
    std::wstring& (std::wstring::*assign)(const std::wstring&) = &std::wstring::operator=;
    (((std::wstring&)slot.nameStorage).*assign)((const std::wstring&)entry.nameStorage);
    slot.flags = entry.flags;
}

template void MessageFactoryRegistry::RegisterText<AreaTransitionMessage>(const std::wstring& name);
