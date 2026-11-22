#include "SmartData/IAttribute.h"  // verified class header (tools/adopt.py)
namespace ECBase {
template <class K, class V, class P>
class ECHashMap {
public:
    ECHashMap(void* source);
    ~ECHashMap();
    int pad[4];
};
template <class T>
class ECHashParams {};
}

namespace SmartData {
class Storage {
public:
    Storage(void* source) : members0C((char*)source + 0xc) {
        unk08 = 0;
        *(volatile int*)&pad04 = 0xade300;
    }
    int pad04;
    int unk08;
    ECBase::ECHashMap<unsigned int, IAttribute*, ECBase::ECHashParams<unsigned int> > members0C;
};

class Attribute : public IAttribute, public Storage {
public:
    Attribute(void* source);
    ~Attribute() {}
};
}

// FUNCTION: 0x00895130
SmartData::Attribute::Attribute(void* source) : Storage(source)
{
    *(int*)this = 0xaffb64;
    pad04 = 0xaffb50;
}
