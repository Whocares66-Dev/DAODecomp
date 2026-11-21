// Candidate for 0x004B4C40 MessageFactoryRegistry::RegisterText<SetAddInSeenMessage>.

#include "SetAddInSeenMessage.h"  // verified class header (tools/adopt.py)
namespace std {
struct wstring {
    int unk0;
    wchar_t* ptr4;      // inline buffer starts at +4 when capacity < 8
    int unk8[3];
    int length;         // +0x14
    unsigned capacity;  // +0x18
    wstring(const wstring& s);
    ~wstring();
    wstring& operator=(const wstring& s);
};
}

namespace stdext {
template<class K, class V>
struct hash_map {
    V& operator[](const K& key);
};
}

unsigned int Crc32Wide(void* data, int length);



namespace Messages {
struct MessageFactoryEntry {
    void* create;          // +0
    std::wstring name;     // +4
    unsigned unk20;        // +0x20
    MessageFactoryEntry(void* c, const std::wstring& n) : create(c), name(n) {
        unk20 = 0;
    }
    ~MessageFactoryEntry();
};
}

class MessageFactoryRegistry {
public:
    template<class T> void RegisterText(const std::wstring& name);
};

// FUNCTION: 0x004B4C40
template<>
void MessageFactoryRegistry::RegisterText<SetAddInSeenMessage>(const std::wstring& messageName) {
    int len = messageName.length;
    void* data;
    if (messageName.capacity >= 8)
        data = (void*)messageName.ptr4;
    else
        data = (void*)&messageName.ptr4;
    unsigned id = Crc32Wide(data, len);
    Messages::MessageFactoryEntry entry((void*)&SetAddInSeenMessage::Create, messageName);
    stdext::hash_map<unsigned, Messages::MessageFactoryEntry>* map =
        (stdext::hash_map<unsigned, Messages::MessageFactoryEntry>*)this;
    Messages::MessageFactoryEntry& e = (*map)[id];
    e.create = entry.create;
    e.name = entry.name;
    e.unk20 = entry.unk20;
}
