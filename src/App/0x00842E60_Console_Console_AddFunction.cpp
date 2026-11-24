#include "ECBase/ECString.h"
// Candidate for 0x00842E60 Console::Console::AddFunction.

namespace std {


template<class K, class V>
struct map {
    bool insert(const K& key, V* value);
};
}


namespace Console {
class Console {
public:
    int unk0;
    std::map<ECBase::ECString, unsigned int> Console_data;
    bool AddFunction(unsigned int func, void* name);
};
}

// FUNCTION: 0x00842E60
bool Console::Console::AddFunction(unsigned int func, void* name)
{
    unsigned int value = func;
    ECBase::ECString key;
    ECBase::ECString* sb = (ECBase::ECString*)name;
    sb->ToLowerAscii(key);
    return Console_data.insert(key, &value);
}
