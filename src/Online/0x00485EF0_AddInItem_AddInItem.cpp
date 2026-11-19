namespace std {
struct wstring {
    int pad[7];
    wstring(const wchar_t* s);
    ~wstring();
};

template<class A, class B> struct pair { A first; B second; };

template<class T> struct vector {
    int pad[3];
    vector(unsigned int n);
    void _Tidy();
    ~vector() { _Tidy(); }
};
}

struct PrereqItem { int pad[7]; };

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
    std::vector<PrereqItem> v1b0;
    int pad1bc;
    std::vector<std::pair<std::wstring, int> > v1c0;
    AddInItem();
    ~AddInItem();
};

// FUNCTION: 0x00485EF0
AddInItem::AddInItem() : w00(L""), w1c(L""), w38(L""), w54(L""), w70(L""), w8c(L""), wa8(L""), wc4(L""), we0(L""), wfc(L""), w118(L""),
    unk134(-1), unk138(-1), unk13C(-1), unk140(0), unk141(0), unk144(-1), unk148(-1),
    w14c(L""), w168(L""), w184(L""), unk1a0(0), unk1a4(0), unk1a5(0), unk1a6(0), unk1a7(0), unk1a8(0), unk1ac(0),
    v1b0(0), v1c0(0)
{
}
