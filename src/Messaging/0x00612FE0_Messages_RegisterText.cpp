#include "ECBase/ECString.h"
// Candidate for 0x00612FE0 Messages::RegisterText<GUI::UpdatePortraitMessage>.



unsigned int Crc32Wide(void* data, int length);

namespace GUI {
class UpdatePortraitMessage {
public:
    static void* Create();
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
        ECBase::ECString name;
        int unk20;
        MessageFactoryEntry(void* (*c)(), const ECBase::ECString& n) : create(c), name(n) {
            unk20 = 0;
        }
        ~MessageFactoryEntry();
    };

    stdext::hash_map<unsigned int, Messages::MessageFactoryEntry> table;
    template<class T> void RegisterText(const ECBase::ECString& name);
};

// FUNCTION: 0x00612FE0
template<> void Messages::RegisterText<GUI::UpdatePortraitMessage>(const ECBase::ECString& name) {
    int length = name.size();
    unsigned int key = Crc32Wide((void*)name.c_str(), length);
    *table[&key] = Messages::MessageFactoryEntry(GUI::UpdatePortraitMessage::Create, name);
}
