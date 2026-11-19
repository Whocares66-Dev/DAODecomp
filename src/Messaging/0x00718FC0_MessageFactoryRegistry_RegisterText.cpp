// Candidate for 0x00718FC0 MessageFactoryRegistry::RegisterText<AreaTransitionMessage>.

namespace std {
class wstring {
public:
    int pad[7];
    wstring(const wstring& other);
    ~wstring();
    wstring& operator=(const wstring& other);
};
}

unsigned int Crc32Wide(void* data, int length);

class AreaTransitionMessage {
public:
    static void* Create();
};

namespace Messages {
class MessageFactoryEntry {
public:
    void* create;
    std::wstring name;
    int flags;
    MessageFactoryEntry(void* c, const std::wstring& n) : create(c), name(n), flags(0) {}
    ~MessageFactoryEntry();
};
}

namespace stdext {
template<class K, class V> class hash_map {
public:
    V& operator[](const K& key);
};
}

class MessageFactoryRegistry {
public:
    stdext::hash_map<unsigned int, Messages::MessageFactoryEntry> entries;
    template<class T> void RegisterText(const std::wstring& name);
};

// FUNCTION: 0x00718FC0
template<class T> void MessageFactoryRegistry::RegisterText(const std::wstring& name)
{
    int len = *(const int*)((const unsigned char*)&name + 0x14);
    const void* data = *(const unsigned int*)((const unsigned char*)&name + 0x18) >= 8 ? *(void* const*)((const unsigned char*)&name + 4) : (const void*)((const unsigned char*)&name + 4);
    unsigned int key = Crc32Wide((void*)data, len);
    Messages::MessageFactoryEntry entry(T::Create, name);
    Messages::MessageFactoryEntry& slot = entries[key];
    slot.create = entry.create;
    slot.name = entry.name;
    slot.flags = entry.flags;
}

template void MessageFactoryRegistry::RegisterText<AreaTransitionMessage>(const std::wstring& name);
