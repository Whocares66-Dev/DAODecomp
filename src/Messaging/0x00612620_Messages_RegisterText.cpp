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
class GoToJournalPRCTabMessage {
public:
    static void* CreateDefault();
};
}

namespace stdext {
template<class K, class V> class hash_map {
public:
    V* operator[](const K* key);
};
}

class Messages {
public:
    class MessageFactoryEntry {
    public:
        void* (*create)();
        std::wstring name;
        int unk20;
        MessageFactoryEntry(void* (*c)(), const std::wstring& n) : create(c), name(n) {
            unk20 = 0;
        }
        ~MessageFactoryEntry();
    };
    stdext::hash_map<unsigned int, MessageFactoryEntry> table;
    template<class T> void RegisterText(const std::wstring& name);
};

// FUNCTION: 0x00612620
template<> void Messages::RegisterText<GUI::GoToJournalPRCTabMessage>(const std::wstring& name) {
    int length = name.len;
    unsigned int key = Crc32Wide(name.cap >= 8 ? (void*)name.buf[0] : (void*)&name.buf[0], length);
    Messages::MessageFactoryEntry entry(GUI::GoToJournalPRCTabMessage::CreateDefault, name);
    MessageFactoryEntry* dst = table[&key];
    dst->create = entry.create;
    dst->name = entry.name;
    dst->unk20 = entry.unk20;
}
