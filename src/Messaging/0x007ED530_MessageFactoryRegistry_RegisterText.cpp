#include "BuyItemMessage.h"  // verified class header (tools/adopt.py)
#include "ECBase/ECString.h"


unsigned int Crc32Wide(void* data, int length);



namespace Messages {
class MessageFactoryEntry {
public:
    void* (*create)();
    ECBase::ECString name;
    int flag;
    MessageFactoryEntry(void* (*c)(), const ECBase::ECString& n) : create(c), name(n) {
        flag = 0;
    }
    ~MessageFactoryEntry();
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
    stdext::hash_map<unsigned int, Messages::MessageFactoryEntry> table;
    template<class T> void RegisterText(const ECBase::ECString& name);
};

// FUNCTION: 0x007ED530
template<class T> void MessageFactoryRegistry::RegisterText(const ECBase::ECString& name)
{
    int length = name.size();
    unsigned int key = Crc32Wide((void*)name.c_str(), length);
    *table[&key] = Messages::MessageFactoryEntry(T::Create, name);
}

template void MessageFactoryRegistry::RegisterText<BuyItemMessage>(const ECBase::ECString& name);
