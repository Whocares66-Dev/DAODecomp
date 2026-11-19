namespace std {
class wstring {
public:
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

namespace stdext {
template<class K, class V> class hash_map {
public:
    V& operator[](const K& key);
    int pad[1];
};
}

unsigned int Crc32Wide(void* data, int length);

namespace GUI {
class SetCursorMessage {
public:
    static void* CreateDefault();
};
}

namespace Messages {
class MessageFactoryEntry {
public:
    MessageFactoryEntry(void* create, const std::wstring& n, int f)
        : create(create), name(n), flag(f) {}
    ~MessageFactoryEntry();
    void* create;
    std::wstring name;
    int flag;
};
}

class MessageFactoryRegistry {
public:
    static MessageFactoryRegistry* Get();
    template<class T> void RegisterText(const std::wstring& name);
    stdext::hash_map<unsigned int, Messages::MessageFactoryEntry> entries;
};

// FUNCTION: 0x00526370
template<> void MessageFactoryRegistry::RegisterText<GUI::SetCursorMessage>(const std::wstring& name)
{
    unsigned int len = name.size;
    void* data = name.capacity >= 8 ? name.storage.ptr : (void*)&name.storage;
    unsigned int key = Crc32Wide(data, len);
    Messages::MessageFactoryEntry entry(GUI::SetCursorMessage::CreateDefault, name, 0);
    entries[key] = entry;
}
