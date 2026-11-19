namespace std {
class wstring {
public:
    wstring();
    wstring(const wstring& other);
    ~wstring();
private:
    int pad[7];
};
}

namespace Fesl {
class FeslDateTime {
public:
    FeslDateTime();
    ~FeslDateTime();
private:
    int unk0[3];
};
}

namespace ECFileAccess {
class ImageTextInfo {
public:
    ImageTextInfo(std::wstring text);
private:
    int unk0[7];
};
}

namespace Online {
class DatedRecord : public Fesl::FeslDateTime {
public:
    DatedRecord();
private:
    std::wstring first;
    std::wstring second;
    int unk44[3];
    int imageTextInfo[7];
};
}

// FUNCTION: 0x00486A90
namespace Online {
DatedRecord::DatedRecord() {
    ((ECFileAccess::ImageTextInfo*)this->imageTextInfo)->ECFileAccess::ImageTextInfo::ImageTextInfo(std::wstring());
}
}
