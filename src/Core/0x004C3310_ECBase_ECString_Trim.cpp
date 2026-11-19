namespace std {
class wstring {
public:
    int pad[7];
    void substr(void* out, int pos, int count);
};
}

namespace ECBase {
class ECString {
public:
    std::wstring text;
    int FUN_004C10C0(void* chars, int n);
    int FUN_004C1120(void* chars, int n);
    void* Trim(void* out, void* chars);
};
}

// FUNCTION: 0x004C3310
void* ECBase::ECString::Trim(void* out, void* chars)
{
    volatile int tmp = 0;
    unsigned first = FUN_004C10C0(chars, 0);
    unsigned last = FUN_004C1120(chars, -1);
    int count = 1 - (int)first;
    count += (int)last;
    text.substr(out, first, count);
    return out;
}
