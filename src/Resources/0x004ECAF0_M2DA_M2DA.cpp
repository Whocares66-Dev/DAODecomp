namespace std {
class wstring {
public:
    ~wstring();
    int pad[7];
};

template<class T> class vector {
public:
    void _Tidy() throw();
    ~vector() { _Tidy(); }
    int pad[4];
};
}

class C2DASource {
public:
    virtual ~C2DASource() {}
};

class M2DA : public C2DASource {
public:
    std::wstring unk4;
    std::vector<void*> unk20;
    std::vector<void*> unk30;
    int unk40;
    int unk44;
    unsigned char unk48;
    virtual ~M2DA();
    void Clear();
};

// FUNCTION: 0x004ECAF0
M2DA::~M2DA()
{
    Clear();
}
