#include <windows.h>
#include "RimUnloadedMessage.h"  // verified class header (tools/adopt.py)

namespace std {
// The verified string exposes opaque storage; declare its standard assignment API.
template<class T> struct char_traits;
template<class T> class allocator;
template<class T, class Traits = char_traits<T>, class Alloc = allocator<T> >
class basic_string {
public:
    basic_string& operator=(const basic_string&);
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
    // Word-aligned storage preserves the original string's layout and GS behavior.
    int name[sizeof(std::wstring) / sizeof(int)];
    int unk1C;
    MessageFactoryEntry(void* (*f)(), const std::wstring& n) : unk0(f) {
        reinterpret_cast<std::wstring*>(name)->std::wstring::wstring(n);
        unk1C = 0;
    }
    ~MessageFactoryEntry();
};

class BindingTextRegistry : public std::map<unsigned int, MessageFactoryEntry> {
public:
    template<class T> void RegisterBindingText(const std::wstring& name);
};

}

// FUNCTION: 0x0078A9E0
template<class T>
void Messages::BindingTextRegistry::RegisterBindingText(const std::wstring& name)
{
    int length = *reinterpret_cast<const int*>(name.storage + 20);
    unsigned int key = Crc32Wide(*reinterpret_cast<const unsigned int*>(name.storage + 24) >= 8 ? *reinterpret_cast<void* const*>(name.storage + 4) : (void*)(name.storage + 4), length);
    Messages::MessageFactoryEntry tmp(T::Create, name);
    Messages::MessageFactoryEntry& dst = (*this)[key];
    dst.unk0 = tmp.unk0;
    reinterpret_cast<std::basic_string<wchar_t>&>(dst.name) =
        reinterpret_cast<const std::basic_string<wchar_t>&>(tmp.name);
    dst.unk1C = tmp.unk1C;
}

template void Messages::BindingTextRegistry::RegisterBindingText<RimUnloadedMessage>(const std::wstring& name);
