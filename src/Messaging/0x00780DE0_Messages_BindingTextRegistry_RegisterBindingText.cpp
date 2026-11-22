#include <windows.h>
#include "SelectPartyMemberIndexMessage.h"  // verified class header (tools/adopt.py)

namespace std {
class wstring {
public:
    int unk0;
    union {
        wchar_t buf[8];
        wchar_t* ptr;
    };
    int length;
    unsigned int capacity;
    wstring(const wstring& other);
    wstring& operator=(const wstring& other);
    ~wstring();
};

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

class BindingTextRegistry {
public:
    template<class T> void RegisterBindingText(const std::wstring& name);
};

}

// FUNCTION: 0x00780DE0
template<class T>
void Messages::BindingTextRegistry::RegisterBindingText(const std::wstring& name)
{
    int length = name.length;
    unsigned int key = Crc32Wide(name.capacity >= 8 ? (void*)name.ptr : (void*)name.buf, length);
    Messages::MessageFactoryEntry tmp(T::Create, name);
    std::map<unsigned int, Messages::MessageFactoryEntry>& m = *(std::map<unsigned int, Messages::MessageFactoryEntry>*)this;
    Messages::MessageFactoryEntry& dst = m[key];
    dst.unk0 = tmp.unk0;
    dst.name = tmp.name;
    dst.unk1C = tmp.unk1C;
}

template void Messages::BindingTextRegistry::RegisterBindingText<SelectPartyMemberIndexMessage>(const std::wstring& name);
