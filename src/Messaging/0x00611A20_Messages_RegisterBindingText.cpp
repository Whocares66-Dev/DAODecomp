#include <windows.h>
#include "GUI/InvokeCallbackMessage.h"
#pragma inline_depth(0)
__forceinline void AssignString(std::wstring& dst, const std::wstring& src) {
    typedef std::wstring& (std::wstring::*Assignment)(const std::wstring&);
    Assignment assign = &std::wstring::operator=;
    (dst.*assign)(src);
}

namespace std {
template<class K, class V>
class map {
public:
    V& operator[](const K& key);
    template<class T> void RegisterBindingText(const std::wstring& name);
};
}

unsigned int Crc32Wide(void* data, int length);



namespace Messages {
class MessageFactoryEntry {
public:
    void* (*unk0)();
    std::wstring name;
    int stringTail[2];
    int unk1C;
    __forceinline MessageFactoryEntry(void* (*f)(), const std::wstring& n) : unk0(f), name(n) {
        unk1C = 0;
    }
    ~MessageFactoryEntry();
};
}

// FUNCTION: 0x00611A20
template<class K, class V> template<class T>
void std::map<K, V>::RegisterBindingText(const std::wstring& name)
{
    int length = reinterpret_cast<const int*>(&name)[5];
    unsigned int key = Crc32Wide(reinterpret_cast<const unsigned int*>(&name)[6] >= 8 ? *(void**)((char*)&name + 4) : (void*)((char*)&name + 4), length);
    Messages::MessageFactoryEntry tmp(T::Create, name);
    Messages::MessageFactoryEntry& dst = (*this)[key];
    dst.unk0 = tmp.unk0;
    AssignString(dst.name, tmp.name);
    dst.unk1C = tmp.unk1C;
}

template void std::map<unsigned int, Messages::MessageFactoryEntry>::RegisterBindingText<GUI::InvokeCallbackMessage>(const std::wstring& name);
