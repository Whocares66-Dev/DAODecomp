#include <windows.h>
#include "ToggleFullScreenGUIMessage.h"

namespace std {
template<class CharT>
class basic_string {
public:
    int unk0;
    union {
        wchar_t buf[8];
        wchar_t* ptr;
    };
    int length;
    unsigned int capacity;
    basic_string(const basic_string& other);
    basic_string& operator=(const basic_string& other);
    ~basic_string();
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
    std::basic_string<wchar_t> name;
    int unk1C;
    MessageFactoryEntry(void* (*f)(), const std::basic_string<wchar_t>& n) : unk0(f), name(n) {
        unk1C = 0;
    }
    ~MessageFactoryEntry();
};

class BindingTextRegistry : public std::map<unsigned int, MessageFactoryEntry> {
public:
    template<class T> void RegisterBindingText(const std::basic_string<wchar_t>& name);
};

}

// FUNCTION: 0x00785520
template<class T>
void Messages::BindingTextRegistry::RegisterBindingText(const std::basic_string<wchar_t>& name)
{
    int length = name.length;
    unsigned int key = Crc32Wide(name.capacity >= 8 ? (void*)name.ptr : (void*)name.buf, length);
    Messages::MessageFactoryEntry tmp(T::Create, name);
    Messages::MessageFactoryEntry& dst = (*this)[key];
    dst.unk0 = tmp.unk0;
    dst.name = tmp.name;
    dst.unk1C = tmp.unk1C;
}

template void Messages::BindingTextRegistry::RegisterBindingText<ToggleFullScreenGUIMessage>(const std::basic_string<wchar_t>& name);
