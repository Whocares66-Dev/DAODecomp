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
    V* operator[](K* key);
};
}

namespace Messages {
class MessageFactoryEntry {
public:
    MessageFactoryEntry(void* c, const std::wstring& n) : create(c), name(n), flag(0) {}
    ~MessageFactoryEntry();
    void* create;
    std::wstring name;
    unsigned flag;
};
}

namespace GUI {
class PrintToLogWindowMessage {
public:
    static void* CreateDefault();
};
}

class MessageFactoryRegistry {
public:
    static MessageFactoryRegistry* Get();
    template<class T> void RegisterText(const std::wstring& name);
};

// FUNCTION: 0x00526070
template<> void MessageFactoryRegistry::RegisterText<GUI::PrintToLogWindowMessage>(const std::wstring& name)
{
    int len = name.size;
    void* data;
    if (name.capacity >= 8) {
        data = name.storage.ptr;
    } else {
        data = (void*)&name.storage;
    }
    unsigned key = Crc32Wide(data, len);
    Messages::MessageFactoryEntry e(GUI::PrintToLogWindowMessage::CreateDefault, name);
    Messages::MessageFactoryEntry* slot = ((stdext::hash_map<unsigned int, Messages::MessageFactoryEntry>*)this)->operator[](&key);
    slot->create = e.create;
    slot->name = e.name;
    slot->flag = e.flag;
}
