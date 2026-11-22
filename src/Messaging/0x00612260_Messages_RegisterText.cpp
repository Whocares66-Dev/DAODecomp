// Candidate for 0x00612260 Messages::RegisterText<GUI::ShowContainerGUIMessage>.

#include "GUI/ShowContainerGUIMessage.h"  // verified class header (tools/adopt.py)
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


namespace stdext {
template<class K, class V> class hash_map {
public:
    V* operator[](const unsigned int* key);
};
}

namespace Messages {
    class MessageFactoryEntry {
    public:
        Messages::Message* (*create)();
        std::wstring name;
        int unk20;
        MessageFactoryEntry(Messages::Message* (*c)(), const std::wstring& n) : create(c), name(n) {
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

// FUNCTION: 0x00612260
template<> void MessageFactoryRegistry::RegisterText<GUI::ShowContainerGUIMessage>(const std::wstring& name) {
    int length = name.len;
    unsigned int key = Crc32Wide(name.cap >= 8 ? (void*)name.buf[0] : (void*)&name.buf[0], length);
    Messages::MessageFactoryEntry entry(GUI::ShowContainerGUIMessage::Create, name);
    *table[&key] = entry;
}
