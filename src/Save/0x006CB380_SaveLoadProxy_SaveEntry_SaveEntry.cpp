namespace std {
class wstring {
public:
    wstring();
    ~wstring();
    int pad[6];
};
}

namespace SaveLoadProxy {
class SaveEntry {
public:
    SaveEntry();
    std::wstring first;
    int unk18[6];
    std::wstring second;
};
}

// FUNCTION: 0x006CB380
SaveLoadProxy::SaveEntry::SaveEntry() {}
