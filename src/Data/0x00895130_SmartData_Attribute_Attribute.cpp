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
class IAttribute {
public:
    IAttribute() { *(int*)this = 0xaddcfc; }
    ~IAttribute() { vp = 0; }
    int vp;
};

class Attribute : public IAttribute {
public:
    Attribute(void* source);
    ~Attribute() {}
    int pad04;
    int unk08;
    ECBase::ECHashMap<unsigned int, IAttribute*, ECBase::ECHashParams<unsigned int> > members0C;
};
}

// FUNCTION: 0x00895130
SmartData::Attribute::Attribute(void* source) : members0C((char*)source + 0xc)
{
    unk08 = 0;
    *(volatile int*)((char*)this + 4) = 0xade300;
    *(int*)this = 0xaffb64;
    pad04 = 0xaffb50;
}
