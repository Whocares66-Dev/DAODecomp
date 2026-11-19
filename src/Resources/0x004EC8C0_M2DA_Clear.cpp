// Candidate for 0x004EC8C0 M2DA::Clear. Check: python tools/daocheck.py <this file>

extern unsigned char DAT_00adef14;

namespace Gff4 {
struct StructReader;
}

namespace std {
template<class T> class vector {
public:
    void _Tidy(bool erase);
    int pad[4];
};
}

namespace ECBase {
struct unk_ptr;

class ECString {
public:
    void Assign(const wchar_t* s);
    int pad[7];
};

template<class T> class ECDynArray {
public:
    void DeleteAllVirtual(unsigned char freeStorage);
    int pad[4];
};
}

class M2DA {
public:
    int pad0;
    ECBase::ECString unk4;
    std::vector<Gff4::StructReader> unk20;
    ECBase::ECDynArray<ECBase::unk_ptr> unk30;
    int unk40;
    int unk44;
    unsigned char unk48;
    void Clear();
};

// FUNCTION: 0x004EC8C0
void M2DA::Clear()
{
    unk40 = 0;
    unk44 = 0;
    unk48 = 0;
    unk4.Assign((const wchar_t*)&DAT_00adef14);
    unk20._Tidy(true);
    unk30.DeleteAllVirtual(1);
}
