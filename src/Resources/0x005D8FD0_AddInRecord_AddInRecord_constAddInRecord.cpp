namespace ECBase {
class ECString {
public:
    bool operator==(const ECString& other);
};
}

namespace std {
class wstring : public ECBase::ECString {
public:
    wchar_t pad[14];
    wstring();
    wstring(const wstring& other);
    ~wstring();
};

template<class T>
class vector {
public:
    vector(unsigned int n);
    vector(const vector& other);
    void _Tidy();
    ~vector() { _Tidy(); }
    int pad[4];
};
}

struct PrereqItem;

class AddInRecord {
public:
    AddInRecord(const AddInRecord& source);
    std::wstring w00;
    std::wstring w1c;
    std::wstring w38;
    std::wstring w54;
    std::wstring w70;
    std::wstring w8c;
    std::wstring wa8;
    std::wstring wc4;
    std::wstring we0;
    std::wstring wfc;
    std::wstring w118;
    std::wstring w134;
    int pad150;
    int sortKey;
    int pad158;
    unsigned char pad15c;
    unsigned char pad15d;
    unsigned char b15e;
    unsigned char b15f;
    unsigned char b160;
    unsigned char pad161;
    unsigned char pad162;
    unsigned char pad163;
    int i164;
    int pad168;
    unsigned char b16c;
    unsigned char pad16d;
    unsigned char pad16e;
    unsigned char pad16f;
    int pad170;
    unsigned char b174;
    unsigned char b175;
    unsigned char b176;
    unsigned char b177;
    int i178;
    std::wstring w17c;
    std::wstring w198;
    std::wstring w1b4;
    std::wstring w1d0;
    std::wstring w1ec;
    std::wstring w208;
    std::wstring w224;
    std::wstring w240;
    std::wstring w25c;
    std::wstring w278;
    std::vector<PrereqItem> v294;
    ~AddInRecord();
};

// FUNCTION: 0x005D8FD0
AddInRecord::AddInRecord(const AddInRecord& source)
    : w00(source.w00), w1c(source.w1c), w38(source.w38), w54(source.w54), w70(source.w70),
      w8c(source.w8c), wa8(source.wa8), wc4(source.wc4), we0(source.we0), wfc(source.wfc),
      w118(source.w118), w134(source.w134),
      pad150(source.pad150), sortKey(source.sortKey), pad158(source.pad158),
      pad15c(source.pad15c), pad15d(source.pad15d), b15e(source.b15e), b15f(source.b15f),
      b160(source.b160), i164(source.i164), pad168(source.pad168), b16c(source.b16c),
      pad170(source.pad170), b174(source.b174), b175(source.b175), b176(source.b176),
      b177(source.b177), i178(source.i178),
      w17c(source.w17c), w198(source.w198), w1b4(source.w1b4), w1d0(source.w1d0),
      w1ec(source.w1ec), w208(source.w208), w224(source.w224), w240(source.w240),
      w25c(source.w25c), w278(source.w278), v294(source.v294)
{
}
