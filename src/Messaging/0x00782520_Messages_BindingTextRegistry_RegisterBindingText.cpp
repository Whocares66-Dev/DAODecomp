#include <windows.h>
#include "MarkCodexAsReadMessage.h"  // verified class header (tools/adopt.py)

namespace std {
template<class K, class V>
class map {
public:
    V& operator[](const K& key);
};
}

// Layout used by this engine's wide-string storage.
struct WideStringLayout {
    int unk0;
    union { wchar_t buf[8]; wchar_t* ptr; };
    int length;
    unsigned int capacity;
};

unsigned int Crc32Wide(void* data, int length);

namespace Messages {

class MessageFactoryEntry {
public:
    void* (*unk0)();
    std::wstring name;
    int nameStorage[6];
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


// FUNCTION: 0x00782520
template<class T>
void Messages::BindingTextRegistry::RegisterBindingText(const std::wstring& name)
{
    const WideStringLayout& storage = reinterpret_cast<const WideStringLayout&>(name);
    int length = storage.length;
    unsigned int key = Crc32Wide(storage.capacity >= 8 ? (void*)storage.ptr : (void*)storage.buf, length);
    Messages::MessageFactoryEntry tmp(T::Create, name);
    Messages::MessageFactoryEntry& dst = (*this)[key];
    dst.unk0 = tmp.unk0;
    std::wstring& (std::wstring::*assign)(const std::wstring&) = &std::wstring::operator=;
    (dst.name.*assign)(tmp.name);
    dst.unk1C = tmp.unk1C;
}

template void Messages::BindingTextRegistry::RegisterBindingText<MarkCodexAsReadMessage>(const std::wstring& name);
