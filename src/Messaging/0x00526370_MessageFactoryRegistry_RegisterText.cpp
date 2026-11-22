#include "GUI/SetCursorMessage.h"  // verified class header (tools/adopt.py)
// VC8 wide-string storage used by the CRC calculation.
struct WideStringStorage {
    int unk0;
    union { int buf[4]; void* ptr; } storage;
    unsigned size;
    unsigned capacity;
};

namespace stdext {
template<class K, class V> class hash_map {
public:
    V& operator[](const K& key);
    int pad[1];
};
}

unsigned int Crc32Wide(void* data, int length);

namespace Messages {
class MessageFactoryEntry {
public:
    MessageFactoryEntry(void* create, const std::wstring& n, int f)
        : create(create), name(n), flag(f) {}
    ~MessageFactoryEntry();

    void* create;
    __declspec(align(4)) std::wstring name;
    int nameStorageWords[6];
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
    const WideStringStorage& storage = reinterpret_cast<const WideStringStorage&>(name);
    unsigned int len = storage.size;
    void* data = storage.capacity >= 8 ? storage.storage.ptr : (void*)&storage.storage;
    unsigned int key = Crc32Wide(data, len);
    Messages::MessageFactoryEntry entry(GUI::SetCursorMessage::CreateDefault, name, 0);
    Messages::MessageFactoryEntry& slot = entries[key];
    slot.create = entry.create;
    std::wstring& (std::wstring::*assign)(const std::wstring&) = &std::wstring::operator=;
    (slot.name.*assign)(entry.name);
    slot.flag = entry.flag;
}
