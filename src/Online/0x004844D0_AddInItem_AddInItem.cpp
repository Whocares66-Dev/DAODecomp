namespace std {
struct wstring {
    int pad[7];
    wstring(const wchar_t* s);
    ~wstring();
};

template<class A, class B> struct pair { A first; B second; };

template<class T> struct vector {
    int pad[3];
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
    int pad140[(0x14c - 0x140) / 4];
    std::wstring w14c;
    std::wstring w168;
    std::wstring w184;
    int pad1a0[(0x1b0 - 0x1a0) / 4];
    std::vector<PrereqItem> v1b0;
    int pad1bc;
    std::vector<std::pair<std::wstring, int> > v1c0;
    ~AddInItem();
};

// FUNCTION: 0x004844D0
AddInItem::~AddInItem() {}
