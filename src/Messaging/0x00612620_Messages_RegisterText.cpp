// The header omits the out-of-line copy assignment used by the registry.
#define wstring(...) wstring(__VA_ARGS__); \
    __if_not_exists(AssignmentResult) { \
        typedef wstring& AssignmentResult; \
        AssignmentResult operator=(const wstring&); \
    }
#include "GUI/GoToJournalPRCTabMessage.h"
#undef wstring

unsigned int Crc32Wide(void* data, int length);

namespace stdext {
template<class K, class V> class hash_map {
public:
    V* operator[](const K* key);
};
}

struct WideStringStorage {
    int pad0;
    union {
        wchar_t buffer[8];
        wchar_t* heap;
    };
    int length;
    unsigned int capacity;
};

namespace Messages {
class MessageFactoryEntry {
public:
    void* (*create)();
    std::wstring name;
    int nameStorage[6];
    int unk20;
    MessageFactoryEntry(void* (*c)(), const std::wstring& n) : create(c), name(n) {
        unk20 = 0;
    }
    ~MessageFactoryEntry();
};
}

class MessageFactoryRegistry {
public:
    stdext::hash_map<unsigned int, Messages::MessageFactoryEntry> table;
    template<class T> void RegisterText(const std::wstring& name);
};

// FUNCTION: 0x00612620
template<> void MessageFactoryRegistry::RegisterText<GUI::GoToJournalPRCTabMessage>(const std::wstring& name) {
    const WideStringStorage& storage = reinterpret_cast<const WideStringStorage&>(name);
    int length = storage.length;
    unsigned int key = Crc32Wide(storage.capacity >= 8 ? (void*)storage.heap : (void*)storage.buffer, length);
    Messages::MessageFactoryEntry entry(GUI::GoToJournalPRCTabMessage::CreateDefault, name);
    Messages::MessageFactoryEntry* dst = table[&key];
    dst->create = entry.create;
    dst->name = entry.name;
    dst->unk20 = entry.unk20;
}

