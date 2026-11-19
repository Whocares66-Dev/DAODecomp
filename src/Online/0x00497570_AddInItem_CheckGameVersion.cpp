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

class ScriptBackend {
public:
    float ForScript_StringToFloat();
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

class AddInItem {
public:
    int pad0[0x1a8 / 4];
    bool unk1A8;
    bool CheckGameVersion();
};

// FUNCTION: 0x00497570
bool AddInItem::CheckGameVersion()
{
    unk1A8 = true;
    EclipseGame* eg = EclipseGame::Get();
    std::wstring s = eg->unkC8->GetVersion();
    int i = s.find(0x2e, 0) + 1;
    unsigned j = s.find(0x2e, i);
    s = ((ECBase::ECString*)&s)->Left(j);
    double a = ((ScriptBackend*)((char*)this + 0x8c))->ForScript_StringToFloat();
    int ok = a <= (double)((ScriptBackend*)&s)->ForScript_StringToFloat();
    unk1A8 = unk1A8 & ok;
    return unk1A8;
}
