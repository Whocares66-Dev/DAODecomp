namespace std {
struct wstring {
    int pad[7];
    wstring(const wchar_t* s);
    ~wstring();
    void operator=(const wstring& other);
};
}

namespace ECBase {
struct PrereqItem { int pad[7]; };
template<class T> class ECDynArray {
public:
    void* operator=(void* other);
};
struct PRCItem { int pad[7]; };
}

class AddInItem {
public:
    std::wstring w00;
    std::wstring w1c;
    std::wstring w38;
    std::wstring w54;
    std::wstring w70;
    std::wstring w8c;
    std::wstring wa8;
    std::wstring wc4;
    std::wstring we0;
    std::wstring wfc;
    std::wstring w118;
    int unk134;
    int unk138;
    int unk13C;
    unsigned char unk140;
    unsigned char unk141;
    int unk144;
    int unk148;
    std::wstring w14c;
    std::wstring w168;
    std::wstring w184;
    int unk1a0;
    unsigned char unk1a4;
    unsigned char unk1a5;
    unsigned char unk1a6;
    unsigned char unk1a7;
    unsigned char unk1a8;
    int unk1ac;
    int pad1b0[4];
    int pad1c0[1];
    void* operator=(void* other);
};

// FUNCTION: 0x0049CDA0
void* AddInItem::operator=(void* other)
{
    AddInItem* o = (AddInItem*)other;
    w00.operator=(o->w00);
    w1c.operator=(o->w1c);
    w38.operator=(o->w38);
    w54.operator=(o->w54);
    w70.operator=(o->w70);
    w8c.operator=(o->w8c);
    wa8.operator=(o->wa8);
    wc4.operator=(o->wc4);
    we0.operator=(o->we0);
    wfc.operator=(o->wfc);
    w118.operator=(o->w118);
    unk134 = o->unk134;
    unk138 = o->unk138;
    unk13C = o->unk13C;
    unk140 = o->unk140;
    unk141 = o->unk141;
    unk144 = o->unk144;
    unk148 = o->unk148;
    w14c.operator=(o->w14c);
    w168.operator=(o->w168);
    w184.operator=(o->w184);
    unk1a0 = o->unk1a0;
    unk1a4 = o->unk1a4;
    unk1a5 = o->unk1a5;
    unk1a6 = o->unk1a6;
    unk1a7 = o->unk1a7;
    unk1a8 = o->unk1a8;
    unk1ac = o->unk1ac;
    ((ECBase::ECDynArray<ECBase::PrereqItem>*)pad1b0)->operator=(o->pad1b0);
    ((ECBase::ECDynArray<ECBase::PRCItem>*)pad1c0)->operator=(o->pad1c0);
    return this;
}
