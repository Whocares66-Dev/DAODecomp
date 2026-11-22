#include <windows.h>
#include "SetClientOptionMessage.h"  // verified class header (tools/adopt.py)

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

#pragma inline_depth(1)
// FUNCTION: 0x0078B5E0
template<class T>
void Messages::BindingTextRegistry::RegisterBindingText(const std::wstring& name)
{
    int length = name.unk[5];
    unsigned int key = Crc32Wide((unsigned int)name.unk[6] >= 8 ? (void*)name.unk[1] : (void*)&name.unk[1], length);
    Messages::MessageFactoryEntry tmp(T::Create, name);
    Messages::MessageFactoryEntry& dst = (*this)[key];
    dst.unk0 = tmp.unk0;
    typedef std::wstring& (std::wstring::*Assign)(const std::wstring&);
    Assign assign = &std::wstring::operator=;
    (dst.name.*assign)(tmp.name);
    dst.unk1C = tmp.unk1C;
}

template void Messages::BindingTextRegistry::RegisterBindingText<SetClientOptionMessage>(const std::wstring& name);


