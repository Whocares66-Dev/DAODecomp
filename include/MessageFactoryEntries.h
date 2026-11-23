#pragma once
#include "VC8WideStringStorage.h"
#include <hash_map>

unsigned int Crc32Wide(void* data, int length);

namespace Messages {
class MessageFactoryEntry {
public:
    void* (*creator)();
    VC8WideStringStorage name;
    int flag20;
    __forceinline MessageFactoryEntry(void* (*create)(), const std::wstring& text)
        : creator(create), name(text), flag20(0) {}
    ~MessageFactoryEntry();
};
}

typedef stdext::hash_map<unsigned int, Messages::MessageFactoryEntry> FactoryEntries;
template<> Messages::MessageFactoryEntry& FactoryEntries::operator[](const unsigned int&);

class MessageFactoryRegistry {
public:
    FactoryEntries entries;
    template<class T> void RegisterText(const std::wstring& name);
};

namespace Messages {
class BindingTextRegistry {
public:
    FactoryEntries entries;
    template<class T> void RegisterBindingText(const std::wstring& name);
};
}

__forceinline void RegisterFactoryText(FactoryEntries& entries, void* (*create)(), const std::wstring& name)
{
    int length = static_cast<int>(name.size());
    unsigned int key = Crc32Wide(const_cast<wchar_t*>(name.c_str()), length);
    Messages::MessageFactoryEntry entry(create, name);
    Messages::MessageFactoryEntry& slot = entries[key];
    slot.creator = entry.creator;
    std::wstring& (std::wstring::*assign)(const std::wstring&) = &std::wstring::operator=;
    (slot.name.get().*assign)(entry.name.get());
    slot.flag20 = entry.flag20;
}
