#include <windows.h>
#include "GUI/PrintToLogMessage.h"  // verified class header (tools/adopt.py)


// The verified header exposes the string storage but omits its assignment API.
// Declare the underlying standard template to retain the out-of-line assignment.
namespace std {
template<class T> struct char_traits;
template<class T> class allocator;
template<class T, class Traits = char_traits<T>, class Alloc = allocator<T> >
class basic_string {
public:
    basic_string& operator=(const basic_string& other);
};
}
unsigned int Crc32Wide(void* data, int length);


namespace Messages {
struct MessageFactoryEntry {
    void* createFn;
    std::wstring name;
    int unk20;
    __forceinline MessageFactoryEntry(void* fn, const std::wstring& n) : createFn(fn), name(n), unk20(0) {}
    ~MessageFactoryEntry();
};
}

namespace stdext {
template<class K, class V> class hash_map {
public:
    V* operator[](const K* key);
};
}

class MessageFactoryRegistry {
public:
    stdext::hash_map<unsigned int, Messages::MessageFactoryEntry> entries;
    static MessageFactoryRegistry* Get();
    template<class T> void RegisterText(const std::wstring& name);
};

// FUNCTION: 0x00525FB0
template<class T> void MessageFactoryRegistry::RegisterText(const std::wstring& name)
{
    int length = name.pad[5];
    void* data;
    if ((unsigned int)name.pad[6] >= 8)
        data = (void*)*(const wchar_t**)&name.pad[1];
    else
        data = (void*)&name.pad[1];
    unsigned int key = Crc32Wide(data, length);
    Messages::MessageFactoryEntry tmp((void*)&T::CreateDefault, name);
    Messages::MessageFactoryEntry* e = entries.operator[](&key);
    e->createFn = tmp.createFn;
    reinterpret_cast<std::basic_string<wchar_t>&>(e->name) =
        reinterpret_cast<const std::basic_string<wchar_t>&>(tmp.name);
    e->unk20 = tmp.unk20;
}

template void MessageFactoryRegistry::RegisterText<GUI::PrintToLogMessage>(const std::wstring& name);


