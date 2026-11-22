#include <windows.h>
#include "SetFullScreenGUIMessage.h"  // verified class header (tools/adopt.py)

namespace std {
template<class K, class V>
class map {
public:
    V& operator[](const K& key);
};
}

unsigned int Crc32Wide(void* data, int length);

namespace Messages {

class MessageFactoryEntry {
public:
    void* (*unk0)();
    std::wstring name;
    int unk1C;
    __forceinline MessageFactoryEntry(void* (*f)(), const std::wstring& n) : unk0(f), name(n) {
        unk1C = 0;
    }
    ~MessageFactoryEntry();
};

class BindingTextRegistry : public std::map<unsigned int, MessageFactoryEntry> {
public:
    template<class T> void RegisterBindingText(const std::wstring& name);
};

}

// Integer-backed storage avoids treating the opaque string representation as a local buffer.
class MessageFactoryEntryStorage {
    int data[9];
public:
    __forceinline MessageFactoryEntryStorage(void* (*c)(), const std::wstring& n) {
        ((Messages::MessageFactoryEntry*)data)->Messages::MessageFactoryEntry::MessageFactoryEntry(c, n);
    }
    __forceinline ~MessageFactoryEntryStorage() {
        ((Messages::MessageFactoryEntry*)data)->Messages::MessageFactoryEntry::~MessageFactoryEntry();
    }
    __forceinline Messages::MessageFactoryEntry& get() { return *(Messages::MessageFactoryEntry*)data; }
};

// FUNCTION: 0x007853A0
template<class T>
void Messages::BindingTextRegistry::RegisterBindingText(const std::wstring& name)
{
    // The verified header keeps the 28-byte VC8 string representation opaque.
    int length = *(const int*)((const char*)&name + 20);
    unsigned int key = Crc32Wide(*(const unsigned int*)((const char*)&name + 24) >= 8 ? *(void* const*)((const char*)&name + 4) : (void*)((const char*)&name + 4), length);
    MessageFactoryEntryStorage storage(T::Create, name);
    Messages::MessageFactoryEntry& tmp = storage.get();
    Messages::MessageFactoryEntry& dst = (*this)[key];
    dst.unk0 = tmp.unk0;
    std::wstring& (std::wstring::*assign)(const std::wstring&) = &std::wstring::operator=;
    (dst.name.*assign)(tmp.name);
    dst.unk1C = tmp.unk1C;
}

template void Messages::BindingTextRegistry::RegisterBindingText<SetFullScreenGUIMessage>(const std::wstring& name);
