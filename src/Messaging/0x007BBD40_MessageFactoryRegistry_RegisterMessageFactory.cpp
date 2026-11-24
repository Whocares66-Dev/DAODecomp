#include <windows.h>
#include "SetCameraPresetMessage.h"  // verified class header (tools/adopt.py)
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
    V& operator[](const K& key);
};
}

class MessageFactoryRegistry {
public:
    stdext::hash_map<unsigned int, Messages::MessageFactoryEntry> entries;
    template<class T> void RegisterMessageFactory(const ECBase::ECString& name);
};

// FUNCTION: 0x007BBD40
template<class T> void MessageFactoryRegistry::RegisterMessageFactory(const ECBase::ECString& name)
{
    entries[Crc32Wide((void*)name.c_str(), (int)name.length())] = Messages::MessageFactoryEntry(T::Create, name);
}

template void MessageFactoryRegistry::RegisterMessageFactory<SetCameraPresetMessage>(const ECBase::ECString& name);
