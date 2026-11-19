namespace ECBase {
class ECString {
public:
    int unk0;
    void* data4;
    int unk8;
    int unkC;
    int unk10;
    int unk14;
    unsigned capacity18;
    int FUN_004C0BF0(unsigned a, unsigned b, void* c, unsigned d, unsigned e);
    bool EndsWith(void* suffix, unsigned n);
};
}

// FUNCTION: 0x004C0EC0
bool ECBase::ECString::EndsWith(void* suffix, unsigned n)
{
    ECString* s = (ECString*)suffix;
    unsigned len = (unsigned)unk14;
    if (len < n) {
        if (len == (unsigned)s->unk14)
            n = len;
        else
            return false;
    } else {
        if ((unsigned)s->unk14 < n)
            return false;
    }
    return FUN_004C0BF0(len - n, n, suffix, (unsigned)s->unk14 - n, n) == 0;
}
