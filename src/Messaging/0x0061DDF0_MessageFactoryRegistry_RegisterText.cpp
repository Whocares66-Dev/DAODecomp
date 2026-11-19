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

unsigned int Crc32Wide(void* data, int length);

namespace GUI {
class UpdateLanguageSelectionMessage {
public:
    static void* Create();
};
}

namespace Messages {
class MessageFactoryEntry {
public:
    MessageFactoryEntry(void* c, const std::wstring& t) : create(c), text(t), flags(0) {}
    ~MessageFactoryEntry();
    void* create;
    std::wstring text;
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

// FUNCTION: 0x0061DDF0
template<class T> void MessageFactoryRegistry::RegisterText(const std::wstring& name)
{
    int len = name.size;
    void* data = (name.capacity >= 8) ? name.storage.ptr : (void*)&name.storage;
    unsigned key = Crc32Wide(data, len);
    Messages::MessageFactoryEntry e(T::Create, name);
    Messages::MessageFactoryEntry* dst = entries[&key];
    dst->create = e.create;
    dst->text = e.text;
    dst->flags = e.flags;
}

template void MessageFactoryRegistry::RegisterText<GUI::UpdateLanguageSelectionMessage>(const std::wstring& name);
