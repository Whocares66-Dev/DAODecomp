namespace NXU {

struct TiXmlAttributeLink {
    char pad0[0x14];
    int* f14;
    int* f18;
};

class TiXmlAttribute {
public:
    char pad0[0x20];
    TiXmlAttributeLink* link;

    void* Next();
};

}

// FUNCTION: 0x008D6090
void* NXU::TiXmlAttribute::Next()
{
    NXU::TiXmlAttributeLink* p = link;
    if (*p->f18 == 0 && *p->f14 == 0) {
        return 0;
    }
    return p;
}
