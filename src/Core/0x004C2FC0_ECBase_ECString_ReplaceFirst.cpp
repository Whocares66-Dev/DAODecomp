namespace std {
class wstring {
public:
    unsigned find(const wstring& s, unsigned start);
    wstring& replace(unsigned pos, unsigned count, const wstring& s);
};
}

namespace ECBase {
class ECString {
public:
    std::wstring text;
    int pad4[4];
    int unk14;
    int ReplaceFirst(ECString* from, ECString* to, int start);
    void ReplaceAll(ECString* from, ECString* to);
};
}

// FUNCTION: 0x004C2FC0
int ECBase::ECString::ReplaceFirst(ECString* from, ECString* to, int start)
{
    int r = text.find(from->text, start);
    if (r != -1) {
        text.replace(r, from->unk14, to->text);
        return r;
    }
    return -1;
}
