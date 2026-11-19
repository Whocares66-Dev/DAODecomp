// Candidate for 0x004A5310 DADM::ContentEntry::~ContentEntry.

namespace std {
class wstring {
public:
    wstring();
    ~wstring();
private:
    int pad[7];
};
}

namespace DADM {
class ContentEntry {
public:
    ~ContentEntry();
private:
    int unk00;
    int unk04;
    std::wstring name08;
    std::wstring name24;
    std::wstring name40;
    int unk5C;
};
}

// FUNCTION: 0x004A5310
DADM::ContentEntry::~ContentEntry()
{
}
