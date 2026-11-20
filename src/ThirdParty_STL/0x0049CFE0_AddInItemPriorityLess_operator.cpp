namespace std {
struct wstring {
    int pad[7];
    wstring(const wchar_t* s);
    ~wstring();
};
template<class T> struct vector { int pad[4]; void _Tidy(); ~vector() { _Tidy(); } };
template<class A, class B> struct pair { A first; B second; };
}
struct PrereqItem { int pad[7]; };
class AddInItem {
public:
    std::wstring w00, w1c, w38, w54, w70, w8c, wa8, wc4, we0, wfc, w118;
    int unk134, unk138, unk13C;
    int unk140[3];
    std::wstring w14c, w168, w184;
    int pad1a0[4];
    std::vector<PrereqItem> v1b0;
    std::vector<std::pair<std::wstring, int> > v1c0;
    ~AddInItem();
};
class AddInItemPriorityLess {
public:
    bool operator()(AddInItem a, AddInItem b) const;
};
// FUNCTION: 0x0049CFE0
bool AddInItemPriorityLess::operator()(AddInItem a, AddInItem b) const {
    bool r = a.unk13C < b.unk13C;
    return r;
}


