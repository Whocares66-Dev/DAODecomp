#include <stddef.h>

struct InPlaceString {};
__forceinline void* operator new(size_t, void* storage, InPlaceString) { return storage; }
#include "ErrorResultMessage.h"  // verified class header (tools/adopt.py)
// The game calls the out-of-line wide string assignment operator.
#pragma warning(disable: 4483)
extern "C" void __cdecl __identifier("??4wstring@std@@QAEAAV01@ABV01@@Z")();
typedef std::wstring& (__thiscall *WideStringAssign)(std::wstring*, const std::wstring&);

unsigned int Crc32Wide(void* data, int length);

namespace Messages {
class MessageFactoryEntry {
public:
    __forceinline MessageFactoryEntry(void* c, const std::wstring& t) : create(c) { new (textStorage, InPlaceString()) std::wstring(t); flags = 0; }
    ~MessageFactoryEntry();
    void* create;
    // Pointer-aligned storage for the in-place string.
    void* textStorage[sizeof(std::wstring) / sizeof(void*)];
    std::wstring& text() { return *reinterpret_cast<std::wstring*>(textStorage); }
    unsigned flags;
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
    static MessageFactoryRegistry* Get();
    template<class T> void RegisterText(const std::wstring& name);
    stdext::hash_map<unsigned int, Messages::MessageFactoryEntry> entries;
};

// FUNCTION: 0x0061DBB0
template<class T> void MessageFactoryRegistry::RegisterText(const std::wstring& name)
{
    // VC8 string representation: allocator, inline buffer, length, capacity.
    const unsigned* words = reinterpret_cast<const unsigned*>(&name);
    int len = words[5];
    void* data = words[6] >= 8 ? *reinterpret_cast<void* const*>(words + 1) : (void*)(words + 1);
    unsigned key = Crc32Wide(data, len);
    Messages::MessageFactoryEntry e(T::Create, name);
    Messages::MessageFactoryEntry* dst = entries[&key];
    dst->create = e.create;
    reinterpret_cast<WideStringAssign>(&__identifier("??4wstring@std@@QAEAAV01@ABV01@@Z"))(&dst->text(), e.text());
    dst->flags = e.flags;
}

template void MessageFactoryRegistry::RegisterText<ErrorResultMessage>(const std::wstring& name);
