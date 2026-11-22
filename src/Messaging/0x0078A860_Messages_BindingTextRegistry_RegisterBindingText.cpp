#include <windows.h>
#include "RimLoadedMessage.h"  // verified class header (tools/adopt.py)

namespace std {
template<class K, class V>
class map {
public:
    V& operator[](const K& key);
};
}

unsigned int Crc32Wide(void* data, int length);

// The registry uses the VC2005 string layout behind the header's opaque view.
namespace RegistryABI {
struct wstring {
    int allocator;
    union { wchar_t buf[8]; wchar_t* ptr; };
    int length;
    unsigned int capacity;
};
}

// Reserve the original string extent without changing the verified header layout.
struct RegistryStringStorage { int words[7]; };
__forceinline void* operator new(size_t, RegistryStringStorage& storage) throw() {
    return storage.words;
}

namespace RegistryStorageABI {
struct wstring {
    RegistryStringStorage storage;
    __forceinline wstring(const std::wstring& source) { new (storage) std::wstring(source); }
    __forceinline ~wstring() { value().~wstring(); }
    __forceinline std::wstring& value() { return *reinterpret_cast<std::wstring*>(storage.words); }
    // Out-of-line std::wstring::operator=, using the original 28-byte ABI view.
    wstring& Assign_FUN_004C2AB0(const wstring& source);
};
}

namespace Messages {

class MessageFactoryEntry {
public:
    void* (*unk0)();
    RegistryStorageABI::wstring name;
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

// FUNCTION: 0x0078A860
template<class T>
void Messages::BindingTextRegistry::RegisterBindingText(const std::wstring& name)
{
    const RegistryABI::wstring& text = reinterpret_cast<const RegistryABI::wstring&>(name);
    int length = text.length;
    unsigned int key = Crc32Wide(text.capacity >= 8 ? (void*)text.ptr : (void*)text.buf, length);
    Messages::MessageFactoryEntry tmp(T::Create, name);
    Messages::MessageFactoryEntry& dst = (*this)[key];
    dst.unk0 = tmp.unk0;
    dst.name.Assign_FUN_004C2AB0(tmp.name);
    dst.unk1C = tmp.unk1C;
}

template void Messages::BindingTextRegistry::RegisterBindingText<RimLoadedMessage>(const std::wstring& name);

