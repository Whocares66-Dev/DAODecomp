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
    ~wstring();
};

template<class T>
class vector {
public:
    void _Tidy();
    ~vector() { _Tidy(); }
    int pad[4];
};
}

struct PrereqItem;

class AddInRecord {
public:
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
    int pad158[(0x17c - 0x158) / 4];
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

// FUNCTION: 0x00484600
AddInRecord::~AddInRecord()
{
}
