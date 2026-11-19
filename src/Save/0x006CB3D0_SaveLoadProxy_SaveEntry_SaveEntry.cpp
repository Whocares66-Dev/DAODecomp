// Candidate for 0x006CB3D0 SaveLoadProxy::SaveEntry::~SaveEntry.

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
    ~SaveEntry();
    std::wstring first;
    int unk18[6];
    std::wstring second;
};
}

// FUNCTION: 0x006CB3D0
SaveLoadProxy::SaveEntry::~SaveEntry() {}
