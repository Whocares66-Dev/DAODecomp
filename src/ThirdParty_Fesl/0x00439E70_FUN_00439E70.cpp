namespace Fesl {
class FeslDateTime {
public:
    FeslDateTime& operator=(const FeslDateTime& rhs);
    unsigned char d[0x10];
};
}

struct Sub68 { int a; void FUN_00438DF0(const Sub68* rhs); };

struct Rec {
    int unk0;
    char a[32];
    char b[32];
    int f44, f48, f4C, f50, f54;
    Fesl::FeslDateTime dt;
    Sub68 s;
    Rec* operator=(const Rec& rhs);
};

// Copies a record: two 32-byte arrays, five ints, a FeslDateTime and a sub-object.
// FUNCTION: 0x00439E70
Rec* Rec::operator=(const Rec& rhs) {
    for (int i = 0; i < 32; i++) a[i] = rhs.a[i];
    for (int i = 0; i < 32; i++) b[i] = rhs.b[i];
    f44 = rhs.f44;
    f48 = rhs.f48;
    f4C = rhs.f4C;
    f50 = rhs.f50;
    f54 = rhs.f54;
    dt = rhs.dt;
    s.FUN_00438DF0(&rhs.s);
    return this;
}
