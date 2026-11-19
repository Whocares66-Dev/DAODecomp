namespace std {
struct wstring {
    void* wstring_copy(void* source);
    ~wstring();
};
}

class ReverbChannelGroup {
public:
    int unk0;
    int unk4;
    std::wstring name;
    std::wstring* GetName(std::wstring* out);
};

// FUNCTION: 0x005BE1C0
std::wstring* ReverbChannelGroup::GetName(std::wstring* out) {
    volatile int tmp = 0;
    out->wstring_copy(&this->name);
    return out;
}
