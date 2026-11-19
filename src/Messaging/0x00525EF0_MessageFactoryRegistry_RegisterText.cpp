namespace std {
class wstring {
public:
    wstring(const wchar_t* s);
    wstring(const wstring& s);
    ~wstring();
    wstring& operator=(const wstring& s);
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

namespace GUI {
class PrintToConsoleMessage {
public:
    static void Create();
};
}

namespace Messages {
class MessageFactoryEntry {
public:
    MessageFactoryEntry(void (*c)(), const std::wstring& n) : create(c), name(n), flags(0) {}
    ~MessageFactoryEntry();
    void (*create)();
    std::wstring name;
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
    stdext::hash_map<unsigned int, Messages::MessageFactoryEntry> map;
    template<class T> void RegisterText(const std::wstring& name);
};

// FUNCTION: 0x00525EF0
template<> void MessageFactoryRegistry::RegisterText<GUI::PrintToConsoleMessage>(const std::wstring& name)
{
    int len = name.size;
    void* data;
    if (name.capacity >= 8) data = name.storage.ptr;
    else data = (void*)&name.storage;
    unsigned key = Crc32Wide(data, len);
    Messages::MessageFactoryEntry temp(&GUI::PrintToConsoleMessage::Create, name);
    Messages::MessageFactoryEntry* e = map[&key];
    e->create = temp.create;
    e->name = temp.name;
    e->flags = temp.flags;
}
