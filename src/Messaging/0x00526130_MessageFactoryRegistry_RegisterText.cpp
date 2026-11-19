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

namespace stdext {
template<class K, class V> class hash_map {
public:
    V* operator[](const K* key);
    int pad[4];
};
}

class MessageFactoryRegistry {
public:
    static MessageFactoryRegistry* Get();
    template<class T> void RegisterText(const std::wstring& name);
    stdext::hash_map<unsigned int, Messages::MessageFactoryEntry> entries;
};

namespace GUI {
class RunConsoleCommandMessage {
public:
    static void* CreateDefault();
};
}

// FUNCTION: 0x00526130
template<> void MessageFactoryRegistry::RegisterText<GUI::RunConsoleCommandMessage>(const std::wstring& name)
{
    unsigned len = name.size;
    void* data = name.capacity >= 8 ? name.storage.ptr : (void*)&name.storage;
    unsigned key = Crc32Wide(data, len);
    Messages::MessageFactoryEntry entry(GUI::RunConsoleCommandMessage::CreateDefault, name);
    Messages::MessageFactoryEntry* dst = entries[&key];
    dst->create = entry.create;
    dst->name = entry.name;
    dst->flag = entry.flag;
}
