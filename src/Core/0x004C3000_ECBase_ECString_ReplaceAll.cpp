namespace ECBase {
class ECString {
public:
    int unk0;
    int pad4[4];
    int unk14;
    int ReplaceFirst(ECString* from, ECString* to, int start);
    void ReplaceAll(ECString* from, ECString* to);
};
}

// FUNCTION: 0x004C3000
void ECBase::ECString::ReplaceAll(ECString* from, ECString* to)
{
    int start = 0;
    int r;
    do {
        r = ReplaceFirst(from, to, start);
        if (r != -1)
            start = to->unk14 + r;
    } while (r != -1);
}
