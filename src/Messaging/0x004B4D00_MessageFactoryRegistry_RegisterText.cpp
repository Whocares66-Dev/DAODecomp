// Candidate for 0x004B4D00 MessageFactoryRegistry::RegisterText<UpdateGameMessage>

#include "UpdateGameMessage.h"  // verified class header (tools/adopt.py)
namespace std {
struct wstring {
    int unk0;
    int bufInl[4];
    int length;
    unsigned int capacity;
    wstring(const wstring& other);
    wstring(const wchar_t* s);
    ~wstring();
    wstring& operator=(const wstring& other);
};
}

unsigned int Crc32Wide(void* data, int length);

namespace Messages {
struct MessageFactoryEntry {
    void* create;
    std::wstring name;
    int flag;
    MessageFactoryEntry(void* c, const std::wstring& n) : create(c), name(n), flag(0) {}
    ~MessageFactoryEntry();
};
}

namespace stdext {
template<class K, class V> struct hash_map {
    V* operator[](K* key);
};
}



class MessageFactoryRegistry {
public:
    stdext::hash_map<unsigned int, Messages::MessageFactoryEntry> entries;
    template<class T> void RegisterText(const std::wstring& name);
};

// FUNCTION: 0x004B4D00
template<> void MessageFactoryRegistry::RegisterText<UpdateGameMessage>(const std::wstring& name) {
    int len = name.length;
    void* data;
    if (name.capacity >= 8) {
        data = *(void**)((char*)&name + 4);
    } else {
        data = (void*)((char*)&name + 4);
    }
    unsigned int key = Crc32Wide(data, len);
    Messages::MessageFactoryEntry tmp(UpdateGameMessage::Create, name);
    Messages::MessageFactoryEntry* e = entries[&key];
    e->create = tmp.create;
    e->name = tmp.name;
    e->flag = tmp.flag;
}
