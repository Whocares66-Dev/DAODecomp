#include <windows.h>
#include "HideGUIScreenMessage.h"  // verified class header (tools/adopt.py)

namespace std {
template<class K, class V>
class map {
public:
    V& operator[](const K& key);
};
}

#pragma inline_depth(0)

unsigned int Crc32Wide(void* data, int length);


namespace Messages {

class MessageFactoryEntry {
public:
    void* (*unk0)();
    std::wstring name;
    int unk1C;
    ~MessageFactoryEntry();
};

class BindingTextRegistry : public std::map<unsigned int, MessageFactoryEntry> {
public:
    template<class T> void RegisterBindingText(const std::wstring& name);
};

}

// FUNCTION: 0x00785B20
template<class T>
void Messages::BindingTextRegistry::RegisterBindingText(const std::wstring& name)
{
    int length = name.pad[5];
    unsigned int key = Crc32Wide((unsigned int)name.pad[6] >= 8 ? (void*)name.pad[1] : (void*)&name.pad[1], length);
    Messages::MessageFactoryEntry tmp = { T::Create, name, 0 };
    Messages::MessageFactoryEntry& dst = (*this)[key];
    dst.unk0 = tmp.unk0;
    (dst.name.*(&std::wstring::operator=))(tmp.name);
    dst.unk1C = tmp.unk1C;
}

template void Messages::BindingTextRegistry::RegisterBindingText<HideGUIScreenMessage>(const std::wstring& name);
