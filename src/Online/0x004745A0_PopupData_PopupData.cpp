namespace std {
struct wstring {
    int pad[7];
    wstring();
    ~wstring();
};
}

class LocString {
public:
    int pad[10];
    LocString();
    ~LocString();
};

class PopupData {
public:
    PopupData();
    LocString first;
    LocString locs28[4];
    std::wstring slots[4];
    int pad138;
    LocString tail13c;
};

// FUNCTION: 0x004745A0
PopupData::PopupData()
{
}
