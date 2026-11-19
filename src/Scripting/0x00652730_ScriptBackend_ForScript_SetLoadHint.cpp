namespace std {
    struct wstring {
        void operator=(const wstring& other);
    };
}

class Stub {
public:
    virtual void vfunc0();
    virtual void vfunc1();
    virtual void vfunc2();
    virtual void vfunc3();
    virtual void vfunc4();
    virtual void vfunc5();
    virtual void vfunc6();
    virtual void vfunc7();
    virtual void vfunc8();
    virtual void vfunc9();
    void* GetAddress_0xC();
};

struct LoadHint {
    unsigned char kind;
    int unk4;
    std::wstring name;
    int pad1C[6];
    unsigned char flag24;
    unsigned char flag25;
    unsigned char flag26;
};

class ScriptBackend {
public:
    int pad0[0xc0 / 4];
    Stub loadHint;
    void ForScript_SetLoadHint(LoadHint* hint);
};

// FUNCTION: 0x00652730
void ScriptBackend::ForScript_SetLoadHint(LoadHint* hint)
{
    LoadHint* dst = (LoadHint*)loadHint.GetAddress_0xC();
    dst->kind = hint->kind;
    dst->unk4 = hint->unk4;
    dst->name = hint->name;
    dst->flag24 = hint->flag24;
    dst->flag25 = hint->flag25;
    dst->flag26 = hint->flag26;
    loadHint.vfunc9();
}
