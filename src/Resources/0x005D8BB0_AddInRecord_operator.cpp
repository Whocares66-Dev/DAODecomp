namespace ECBase {
class ECString {
public:
    bool operator==(const ECString& other);
};

template<class T>
class ECDynArray {
public:
    void* operator=(void* other);
};
}

namespace std {
class wstring : public ECBase::ECString {
public:
    wchar_t pad[14];
    wstring();
    ~wstring();
    wstring& operator=(const wstring& other);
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
    ECBase::ECDynArray<PrereqItem> v294;
    void* operator=(void* source);
};

// FUNCTION: 0x005D8BB0
void* AddInRecord::operator=(void* source)
{
    AddInRecord* s = (AddInRecord*)source;
    w00 = s->w00;
    w1c = s->w1c;
    w38 = s->w38;
    w54 = s->w54;
    w70 = s->w70;
    w8c = s->w8c;
    wa8 = s->wa8;
    wc4 = s->wc4;
    we0 = s->we0;
    wfc = s->wfc;
    w118 = s->w118;
    w134 = s->w134;
    pad150 = s->pad150;
    sortKey = s->sortKey;
    pad158 = s->pad158;
    pad15c = s->pad15c;
    pad15d = s->pad15d;
    b15e = s->b15e;
    b15f = s->b15f;
    b160 = s->b160;
    i164 = s->i164;
    pad168 = s->pad168;
    b16c = s->b16c;
    pad170 = s->pad170;
    b174 = s->b174;
    b175 = s->b175;
    b176 = s->b176;
    b177 = s->b177;
    i178 = s->i178;
    w17c = s->w17c;
    w198 = s->w198;
    w1b4 = s->w1b4;
    w1d0 = s->w1d0;
    w1ec = s->w1ec;
    w208 = s->w208;
    w224 = s->w224;
    w240 = s->w240;
    w25c = s->w25c;
    w278 = s->w278;
    v294.operator=((void*)&s->v294);
    return this;
}
