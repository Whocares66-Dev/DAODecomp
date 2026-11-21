namespace std {
class wstring {
    int pad[7];
public:
    wstring(const wstring&);
    ~wstring();
};
}
namespace ECFileAccess {
class ImageTextInfo {
public:
    ImageTextInfo(const ImageTextInfo&);
    ~ImageTextInfo();
};
}
namespace Fesl {
class FeslDate {
public:
    virtual ~FeslDate();
    unsigned char unk4, unk5;
    unsigned short unk6;
    FeslDate(const FeslDate& other) : unk4(other.unk4), unk5(other.unk5), unk6(other.unk6) {}
};
class FeslDateTime : public FeslDate {
public:
    unsigned char unk8, unk9, unkA;
    FeslDateTime(const FeslDateTime& other) : FeslDate(other), unk8(other.unk8), unk9(other.unk9), unkA(other.unkA) {}
};
}
namespace Online {
class __declspec(novtable) DatedRecord : public Fesl::FeslDateTime {
public:
    std::wstring unkC, unk28;
    unsigned char unk44, unk45;
    int unk48, unk4C;
    ECFileAccess::ImageTextInfo unk50;
    DatedRecord(const DatedRecord& other);
};
// Copies the date, time, strings and image text information.
// FUNCTION: 0x00485C80
DatedRecord::DatedRecord(const DatedRecord& other)
    : Fesl::FeslDateTime(other),
      unkC(other.unkC), unk28(other.unk28), unk44(other.unk44), unk45(other.unk45),
      unk48(other.unk48), unk4C(other.unk4C), unk50(other.unk50) {}
}
