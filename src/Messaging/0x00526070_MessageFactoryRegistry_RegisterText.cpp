// Supply the out-of-line assignment declaration missing from the minimal
// verified string interface, without changing its seven-word storage layout.
#define data data[7]; wstring& operator=(const wstring& other); typedef int StorageArray
#include "GUI/PrintToLogWindowMessage.h"
#undef data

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

class MessageFactoryRegistry {
public:
    static MessageFactoryRegistry* Get();
    template<class T> void RegisterText(const std::wstring& name);
};

// FUNCTION: 0x00526070
template<> void MessageFactoryRegistry::RegisterText<GUI::PrintToLogWindowMessage>(const std::wstring& name)
{
    int len = name.data[5];
    void* data;
    if ((unsigned)name.data[6] >= 8) {
        data = (void*)name.data[1];
    } else {
        data = (void*)&name.data[1];
    }
    unsigned key = Crc32Wide(data, len);
    Messages::MessageFactoryEntry e(GUI::PrintToLogWindowMessage::CreateDefault, name);
    Messages::MessageFactoryEntry* slot = ((stdext::hash_map<unsigned int, Messages::MessageFactoryEntry>*)this)->operator[](&key);
    slot->create = e.create;
    slot->name = e.name;
    slot->flag = e.flag;
}
