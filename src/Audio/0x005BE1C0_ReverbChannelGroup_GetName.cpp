namespace std {
struct wstring {
    wstring(const wstring& source);
    ~wstring();
};
}

class ReverbChannelGroup {
public:
    int unk0;
    int unk4;
    std::wstring name;
    std::wstring GetName();
};

// FUNCTION: 0x005BE1C0
std::wstring ReverbChannelGroup::GetName() {
    return name;
}
