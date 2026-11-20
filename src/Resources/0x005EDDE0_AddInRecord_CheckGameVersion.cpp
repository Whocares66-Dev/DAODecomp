namespace std {
struct wstring {
    wchar_t* ptr;
    unsigned int len;
    unsigned int cap;
    wchar_t buf[8];
    ~wstring();
    int find(wchar_t c, unsigned pos);
    wstring& operator=(const wstring& rhs);
};
}

namespace ECBase {
class ECString {
public:
    std::wstring Left(unsigned n);
};
}

class String {
public:
    float WideToFloat();
};

class GameObj {
public:
    virtual void vf00(); virtual void vf01(); virtual void vf02(); virtual void vf03();
    virtual void vf04(); virtual void vf05(); virtual void vf06(); virtual void vf07();
    virtual void vf08(); virtual void vf09(); virtual void vf0A(); virtual void vf0B();
    virtual void vf0C(); virtual void vf0D(); virtual void vf0E(); virtual void vf0F();
    virtual void vf10(); virtual void vf11(); virtual void vf12(); virtual void vf13();
    virtual void vf14(); virtual void vf15(); virtual void vf16();
    virtual std::wstring GetVersion() const;
};

class EclipseGame {
public:
    int pad0[0xc8 / 4];
    GameObj* unkC8;
    static EclipseGame* Get();
};

class AddInRecord {
public:
    char pad0[0x177];
    bool unk177;
    void CheckGameVersion();
};

// FUNCTION: 0x005EDDE0
void AddInRecord::CheckGameVersion()
{
    unk177 = true;
    EclipseGame* eg = EclipseGame::Get();
    std::wstring s = eg->unkC8->GetVersion();
    int i = s.find(0x2e, 0) + 1;
    unsigned j = s.find(0x2e, i);
    s = ((ECBase::ECString*)&s)->Left(j);
    double a = ((String*)((char*)this + 0x118))->WideToFloat();
    int ok = a <= (double)((String*)&s)->WideToFloat();
    unk177 = unk177 & ok;
}
