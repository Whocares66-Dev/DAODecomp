#include "RetryDownloadOrInstallMessage.h"  // verified class header (tools/adopt.py)
namespace std {
class wstring {
public:
    wstring(const wchar_t* s);
    wstring(const wstring& other);
    ~wstring();
    wstring& operator=(const wstring& other);
    int unk0;
    union {
        int buf[4];
        void* ptr;
    } storage;
    unsigned size;
    unsigned capacity;
};
}

unsigned int Crc32Wide(void* data, int length);

namespace stdext {
template<class K, class V> class hash_map {
public:
    V& operator[](const K& key);
};
}



namespace Messages {
class MessageFactoryEntry {
public:
    MessageFactoryEntry(void* c, const std::wstring& n) : create(c), name(n), flag(0) {}
    ~MessageFactoryEntry();
    void* create;
    std::wstring name;
    int flag;
};
}

class MessageFactoryRegistry {
public:
    stdext::hash_map<unsigned int, Messages::MessageFactoryEntry> factories;
    template<class T> void RegisterText(const std::wstring& name);
};

// FUNCTION: 0x004B4A00
template<> void MessageFactoryRegistry::RegisterText<RetryDownloadOrInstallMessage>(const std::wstring& name)
{
    unsigned int sz = name.size;
    void* p;
    if (name.capacity >= 8)
        p = name.storage.ptr;
    else
        p = (void*)&name.storage;
    unsigned int key = Crc32Wide(p, sz);
    Messages::MessageFactoryEntry entry((void*)&RetryDownloadOrInstallMessage::Create, name);
    factories[key] = entry;
}
