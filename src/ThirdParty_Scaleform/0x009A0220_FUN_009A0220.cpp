// Stand-in layout: this+0x14 is a sub-object whose methods 0x90F390 and 0x90F560 are called on it;
// this+0x2a is a flags word that gets bit 0x100 set.

int FUN_0091F8A0(unsigned short* p);

class Sub14 {
public:
    void FUN_0090F390(int flag);
    void FUN_0090F560(unsigned short* p, int n);
};

class Obj {
public:
    char pad0[0x14];
    Sub14 sub14;
    char pad1[0x2a - 0x15];
    unsigned short flags;
    void FUN_009A0220(unsigned short* p, int n);
};

// FUNCTION: 0x009A0220
void Obj::FUN_009A0220(unsigned short* p, int n)
{
    if (n == -1) {
        n = FUN_0091F8A0(p);
    }
    sub14.FUN_0090F390(0);
    sub14.FUN_0090F560(p, n);
    flags = flags | 0x100;
}
