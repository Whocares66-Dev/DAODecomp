#include <new>
#include "SaveGameMessage.h"  // verified class header (tools/adopt.py)



// Bind the missing copy-assignment declaration to its VC8 thiscall symbol.
struct WideStringAssignment {
    void FUN_004c2510(const std::wstring&);
    std::wstring& FUN_004c2ab0(const std::wstring&);
};

unsigned int Crc32Wide(void* data, int length);


namespace Messages {
class MessageFactoryEntry {
public:
    void* (*create)();
    struct NameStorage {
        void* allocator;
        void* buffer;
        int inlineTail[3];
        int length;
        unsigned int capacity;
    };
    NameStorage name;
    int flag;
    __forceinline MessageFactoryEntry(void* (*c)(), const std::wstring& n) : create(c) {
        reinterpret_cast<WideStringAssignment*>(&name)->FUN_004c2510(n);
        flag = 0;
    }
    ~MessageFactoryEntry();
};
}

namespace std {
template<class K, class V>
class map {
public:
    V& operator[](const K& key);
};
}

namespace Messages {
class BindingTextRegistry : public std::map<unsigned int, MessageFactoryEntry> {
public:
    template<class T> void RegisterBindingText(const std::wstring& name);
};

}

// FUNCTION: 0x007865A0
template<class T>
void Messages::BindingTextRegistry::RegisterBindingText(const std::wstring& name)
{
    int length = *(const int*)(name.data + 20);
    unsigned int key = Crc32Wide(*(const unsigned int*)(name.data + 24) >= 8 ? *(void* const*)(name.data + 4) : (void*)(name.data + 4), length);
    Messages::MessageFactoryEntry tmp(T::Create, name);
    Messages::MessageFactoryEntry& dst = (*this)[key];
    dst.create = tmp.create;
    reinterpret_cast<WideStringAssignment*>(&dst.name)->FUN_004c2ab0(*reinterpret_cast<const std::wstring*>(&tmp.name));
    dst.flag = tmp.flag;
}

template void Messages::BindingTextRegistry::RegisterBindingText<SaveGameMessage>(const std::wstring& name);
