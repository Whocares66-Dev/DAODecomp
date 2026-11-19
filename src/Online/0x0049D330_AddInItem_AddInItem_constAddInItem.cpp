namespace std {
struct wstring {
    int pad[7];
    wstring(const wchar_t* s);
    wstring(const wstring& s);
    ~wstring();
};

template<class A, class B> struct pair { A first; B second; };

template<class T> struct vector {
    int pad[3];
    vector(unsigned int n);
    vector(const vector& other);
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
    AddInItem(const AddInItem& other);
    ~AddInItem();
};

// FUNCTION: 0x0049D330
AddInItem::AddInItem(const AddInItem& other)
    : w00(other.w00), w1c(other.w1c), w38(other.w38), w54(other.w54), w70(other.w70),
      w8c(other.w8c), wa8(other.wa8), wc4(other.wc4), we0(other.we0), wfc(other.wfc),
      w118(other.w118), unk134(other.unk134), unk138(other.unk138), unk13C(other.unk13C),
      unk140(other.unk140), unk141(other.unk141), unk144(other.unk144), unk148(other.unk148),
      w14c(other.w14c), w168(other.w168), w184(other.w184), unk1a0(other.unk1a0),
      unk1a4(other.unk1a4), unk1a5(other.unk1a5), unk1a6(other.unk1a6), unk1a7(other.unk1a7),
      unk1a8(other.unk1a8), unk1ac(other.unk1ac), v1b0(other.v1b0), v1c0(other.v1c0)
{
}
