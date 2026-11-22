#include <windows.h>
// Supplement the ABI-only string with its external assignment declaration.
// Retain the header's storage member and array bound; add only nonvirtual methods.
#define pad length() const { return pad[5]; } \
    wstring& operator=(const wstring& other); int pad
#include "DisplayFloatyMessage.h"  // verified class header (tools/adopt.py)
#undef pad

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
    MessageFactoryEntry(void* (*f)(), const std::wstring& n) : unk0(f), name(n) {
        unk1C = 0;
    }
    ~MessageFactoryEntry();
};

class BindingTextRegistry : public std::map<unsigned int, MessageFactoryEntry> {
public:
    template<class T> void RegisterBindingText(const std::wstring& name);
};

}

// FUNCTION: 0x00789DE0
template<class T>
void Messages::BindingTextRegistry::RegisterBindingText(const std::wstring& name)
{
    int length = name.length();
    unsigned int key = Crc32Wide((unsigned int)name.pad[6] >= 8 ? (void*)name.pad[1] : (void*)&name.pad[1], length);
    Messages::MessageFactoryEntry tmp(T::Create, name);
    Messages::MessageFactoryEntry& dst = (*this)[key];
    dst.unk0 = tmp.unk0;
    dst.name = tmp.name;
    dst.unk1C = tmp.unk1C;
}

template void Messages::BindingTextRegistry::RegisterBindingText<DisplayFloatyMessage>(const std::wstring& name);
