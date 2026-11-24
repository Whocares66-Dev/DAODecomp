#include "OnMinimapScaleChangedMessage.h"  // verified class header (tools/adopt.py)
#include "ECBase/ECString.h"

namespace Messages {
struct MessageFactoryEntry {
    void* create;
    ECBase::ECString name;
    int flags;
    MessageFactoryEntry(void* c, const ECBase::ECString& n) : create(c), name(n), flags(0) {}
    ~MessageFactoryEntry();
};
}

namespace stdext {
template<class K, class V> class hash_map {
public:
    V& operator[](const K* key);
};
}

unsigned int Crc32Wide(void* data, int length);



class MessageFactoryRegistry {
public:
    stdext::hash_map<unsigned int, Messages::MessageFactoryEntry> entries;
    template<class T> void RegisterMessageFactory(const ECBase::ECString& name);
};

// FUNCTION: 0x006872A0
template<class T> void MessageFactoryRegistry::RegisterMessageFactory(const ECBase::ECString& name)
{
    unsigned int key = Crc32Wide((void*)name.c_str(), (int)name.length());
    entries[&key] = Messages::MessageFactoryEntry(T::Create, name);
}

template void MessageFactoryRegistry::RegisterMessageFactory<OnMinimapScaleChangedMessage>(const ECBase::ECString& name);
