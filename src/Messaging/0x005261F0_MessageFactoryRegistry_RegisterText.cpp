#include <windows.h>

namespace std {
class wstring {
public:
    int pad0;
    int buf[4];
    int len;
    unsigned int cap;
    wstring(const wstring& other);
    ~wstring();
    wstring& operator=(const wstring& other);
};
}

namespace GUI {
class RunClientScriptMessage {
public:
    static void* CreateDefault();
};
}

unsigned int Crc32Wide(void* data, int length);

namespace Messages {
class MessageFactoryEntry {
public:
    void* (*creator)();
    std::wstring name;
    int flag20;
    MessageFactoryEntry(void* (*c)(), const std::wstring& n) : creator(c), name(n), flag20(0) {}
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
    template<class T> void RegisterText(const std::wstring& name);
};

// FUNCTION: 0x005261F0
template<> void MessageFactoryRegistry::RegisterText<GUI::RunClientScriptMessage>(const std::wstring& name)
{
    int length = name.len;
    unsigned int key = Crc32Wide(name.cap >= 8 ? (void*)name.buf[0] : (void*)&name.buf[0], length);
    Messages::MessageFactoryEntry tmp(GUI::RunClientScriptMessage::CreateDefault, name);
    Messages::MessageFactoryEntry* e = entries[&key];
    e->creator = tmp.creator;
    e->name = tmp.name;
    e->flag20 = tmp.flag20;
}
