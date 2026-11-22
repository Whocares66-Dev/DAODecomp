#include <windows.h>
#include "EnableKeyRemappingMessage.h"
#pragma inline_depth(0)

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

#pragma auto_inline(off)
// FUNCTION: 0x0078C4E0
template<class T>
void Messages::BindingTextRegistry::RegisterBindingText(const std::wstring& name)
{
    int length = name.pad[5];
    unsigned int key = Crc32Wide((unsigned int)name.pad[6] >= 8 ? (void*)name.pad[1] : (void*)&name.pad[1], length);
    Messages::MessageFactoryEntry tmp(T::Create, name);
    Messages::MessageFactoryEntry& dst = (*this)[key];
    dst.unk0 = tmp.unk0;
    (dst.name.*(&std::wstring::operator=))(tmp.name);
    dst.unk1C = tmp.unk1C;
}

template void Messages::BindingTextRegistry::RegisterBindingText<EnableKeyRemappingMessage>(const std::wstring& name);
