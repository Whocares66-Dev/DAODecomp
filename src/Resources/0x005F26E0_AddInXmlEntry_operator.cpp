namespace std {
struct wstring {
    int pad[7];
    wstring();
    wstring(const wchar_t* s);
    ~wstring();
    void operator=(const wstring& other);
};

template<class T>
struct vector {
    int pad[7];
    vector(unsigned int n);
    void _Tidy();
    ~vector() { _Tidy(); }
};
}

namespace ECBase {
struct PrereqItem {
    int pad[1];
};

template<class T>
struct ECDynArray {
    int pad[4];
    void* operator=(void* other);
};
}

struct AddInXmlEntry {
    std::wstring w0;
    std::wstring w1;
    std::wstring w2;
    std::wstring w3;
    std::wstring w4;
    std::wstring w5;
    std::wstring w6;
    std::wstring w7;
    std::wstring w8;
    std::wstring w9;
    std::wstring w10;
    std::wstring w11;
    std::wstring w12;
    int unk16C;
    int unk170;
    int unk174;
    unsigned char unk178;
    unsigned char unk179;
    unsigned char unk17A;
    unsigned char pad17B;
    int unk17C;
    int unk180;
    std::wstring w13;
    std::wstring w14;
    std::wstring w15;
    std::wstring w16;
    std::wstring w17;
    std::wstring w18;
    std::wstring w19;
    std::wstring w20;
    std::wstring w21;
    std::wstring w22;
    ECBase::ECDynArray<ECBase::PrereqItem> prereqs;
    int unk2AC;
    int unk2B0;
    int unk2B4;
    int unk2B8;
    int unk2BC;
    int unk2C0;
    void* operator=(AddInXmlEntry* other);
};

// FUNCTION: 0x005F26E0
void* AddInXmlEntry::operator=(AddInXmlEntry* other)
{
    w0.operator=(other->w0);
    w1.operator=(other->w1);
    w2.operator=(other->w2);
    w3.operator=(other->w3);
    w4.operator=(other->w4);
    w5.operator=(other->w5);
    w6.operator=(other->w6);
    w7.operator=(other->w7);
    w8.operator=(other->w8);
    w9.operator=(other->w9);
    w10.operator=(other->w10);
    w11.operator=(other->w11);
    w12.operator=(other->w12);
    unk16C = other->unk16C;
    unk170 = other->unk170;
    unk174 = other->unk174;
    unk178 = other->unk178;
    unk179 = other->unk179;
    unk17A = other->unk17A;
    unk17C = other->unk17C;
    unk180 = other->unk180;
    w13.operator=(other->w13);
    w14.operator=(other->w14);
    w15.operator=(other->w15);
    w16.operator=(other->w16);
    w17.operator=(other->w17);
    w18.operator=(other->w18);
    w19.operator=(other->w19);
    w20.operator=(other->w20);
    w21.operator=(other->w21);
    w22.operator=(other->w22);
    prereqs.operator=(&other->prereqs);
    unk2AC = other->unk2AC;
    unk2B0 = other->unk2B0;
    unk2B4 = other->unk2B4;
    unk2B8 = other->unk2B8;
    unk2BC = other->unk2BC;
    unk2C0 = other->unk2C0;
    return this;
}
