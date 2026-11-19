// Candidate for 0x005262B0 MessageFactoryRegistry::RegisterText<RunScriptMessage>.

namespace std {
class wstring {
public:
    int unk0;
    void* bufPtr;      // +4: heap pointer when capacity >= 8, else inline buffer start
    int unk8[3];
    int length;        // +0x14
    unsigned int capacity;      // +0x18
    wstring(const wstring& other);
    wstring& operator=(const wstring& other);
    ~wstring();
};
}

unsigned int Crc32Wide(void* data, int length);

namespace stdext {
template<class K, class V>
struct hash_map {
    V* operator[](const K& key);
};
}

namespace GUI {
class RunScriptMessage {
public:
    static void* CreateDefault();
};
}

namespace Messages {
class MessageFactoryEntry {
public:
    void* factory;          // +0
    std::wstring name;      // +4
    int flags;              // +0x20
    MessageFactoryEntry(void* f, const std::wstring& n) : factory(f), name(n) { flags = 0; }
    ~MessageFactoryEntry();
};
}

class MessageFactoryRegistry : public stdext::hash_map<unsigned int, Messages::MessageFactoryEntry> {
public:
    static MessageFactoryRegistry* Get();
    template<class T> void RegisterText(const std::wstring& name);
};

// FUNCTION: 0x005262B0
template<> void MessageFactoryRegistry::RegisterText<GUI::RunScriptMessage>(const std::wstring& name) {
    int len = name.length;
    void* data;
    if (name.capacity >= 8) {
        data = name.bufPtr;
    } else {
        data = (void*)&name.bufPtr;
    }
    unsigned int key = Crc32Wide(data, len);
    Messages::MessageFactoryEntry entry((void*)&GUI::RunScriptMessage::CreateDefault, name);
    Messages::MessageFactoryEntry* slot = (*this)[key];
    slot->factory = entry.factory;
    slot->name = entry.name;
    slot->flags = entry.flags;
}
