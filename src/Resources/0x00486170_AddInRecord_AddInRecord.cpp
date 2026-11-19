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
    ~wstring();
};

template<class T>
class vector {
public:
    vector(unsigned int n);
    void _Tidy();
    ~vector() { _Tidy(); }
    int pad[4];
};
}

struct PrereqItem;

class AddInRecord {
public:
    AddInRecord();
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
    int pad2a4[0];
    ~AddInRecord();
};

// FUNCTION: 0x00486170
AddInRecord::AddInRecord()
    : w00(), w1c(), w38(), w54(), w70(), w8c(), wa8(), wc4(), we0(), wfc(), w118(), w134(),
      b15e(0), b15f(1), b160(0), i164(0), b16c(1), b174(0), b175(0), b176(0), b177(1), i178(0),
      w17c(), w198(), w1b4(), w1d0(), w1ec(), w208(), w224(), w240(), w25c(), w278(),
      v294(0)
{
}
