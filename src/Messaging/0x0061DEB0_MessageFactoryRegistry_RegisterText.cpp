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

unsigned int Crc32Wide(void* data, int length);

namespace GUI {
class DoCreateAccountMessage {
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
    template<class T> void RegisterText(const std::wstring& name);
    stdext::hash_map<unsigned int, Messages::MessageFactoryEntry> entries;
};

// FUNCTION: 0x0061DEB0
template<class T> void MessageFactoryRegistry::RegisterText(const std::wstring& name)
{
    int len = name.len;
    void* data = (name.cap >= 8) ? (void*)name.buf[0] : (void*)&name.buf[0];
    unsigned key = Crc32Wide(data, len);
    Messages::MessageFactoryEntry e(T::Create, name);
    Messages::MessageFactoryEntry* dst = entries[&key];
    dst->create = e.create;
    dst->text = e.text;
    dst->flags = e.flags;
}

template void MessageFactoryRegistry::RegisterText<GUI::DoCreateAccountMessage>(const std::wstring& name);
