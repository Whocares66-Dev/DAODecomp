// Candidate for 0x007141A0 CCItem::GetDescription.

namespace std {
class wstring {
public:
    int pad0[7];
    wstring(const wstring& source);
};
}

struct CCItemDescription {
    unsigned char kind;
    int unk4;
    std::wstring text;
    unsigned char f24;
    unsigned char f25;
    unsigned char f26;
    CCItemDescription(const CCItemDescription& o)
        : kind(o.kind), unk4(o.unk4), text(o.text), f24(o.f24), f25(o.f25), f26(o.f26) {}
};

class DescriptionSource {
public:
    void* GetAddress_0xC();
};

class CCItem {
public:
    int pad0[0x51C / 4];
    DescriptionSource description;
    CCItemDescription GetDescription();
};

// FUNCTION: 0x007141A0
CCItemDescription CCItem::GetDescription()
{
    volatile int tmp = 0;
    return *(CCItemDescription*)description.GetAddress_0xC();
}
