namespace std {
class wstring {
public:
    wstring();
    wstring(const wstring& other);
    ~wstring();
    int pad[6];
};
}

namespace SaveLoadProxy {
class SaveEntry {
public:
    SaveEntry();
    SaveEntry(const SaveEntry& src);
    ~SaveEntry();
    std::wstring first;
    int unk18;
    int unk1C;
    int unk20;
    int unk24;
    int unk28;
    int unk2C;
    std::wstring second;
};
}

// FUNCTION: 0x006CB4F0
SaveLoadProxy::SaveEntry::SaveEntry(const SaveEntry& src)
    : first(src.first), unk1C(src.unk1C), unk20(src.unk20), unk28(src.unk28), unk2C(src.unk2C), second(src.second)
{
}
