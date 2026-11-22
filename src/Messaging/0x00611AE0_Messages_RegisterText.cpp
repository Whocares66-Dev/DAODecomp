#include <windows.h>
#include "GUI/ShowInventoryGUIMessage.h"  // verified class header (tools/adopt.py)

namespace std {
class wstring {
public:
    int pad0;
    void* buf;
    int pad1[3];
    int length;
    unsigned int capacity;
    wstring(const wstring& other);
    wstring& operator=(const wstring& other);
    ~wstring();
};
}

unsigned int Crc32Wide(void* data, int length);

namespace Messages {
    typedef void* (*CreateFn)();

    class MessageFactoryEntry {
    public:
        CreateFn createFn;
        std::wstring name;
        int unk20;
        MessageFactoryEntry(CreateFn f, const std::wstring& n, int u) : createFn(f), name(n), unk20(u) {}
        ~MessageFactoryEntry();
    };

}

class MessageFactoryRegistry {
public:
    template<class T> void RegisterText(const std::wstring* name);
};

namespace stdext {
template<class K, class V>
class hash_map {
public:
    V* operator[](const K* key);
};
}

// FUNCTION: 0x00611AE0
template<class T>
void MessageFactoryRegistry::RegisterText(const std::wstring* name)
{
    const void* data;
    int len = name->length;
    if (name->capacity >= 8) {
        data = name->buf;
    } else {
        data = (const char*)name + 4;
    }
    unsigned int key = Crc32Wide((void*)data, len);
    stdext::hash_map<unsigned int, Messages::MessageFactoryEntry>* map =
        (stdext::hash_map<unsigned int, Messages::MessageFactoryEntry>*)this;
    Messages::MessageFactoryEntry tmp(T::Create, *name, 0);
    Messages::MessageFactoryEntry* e = map->operator[](&key);
    e->createFn = tmp.createFn;
    e->name = tmp.name;
    e->unk20 = tmp.unk20;
}

template void MessageFactoryRegistry::RegisterText<GUI::ShowInventoryGUIMessage>(const std::wstring* name);
