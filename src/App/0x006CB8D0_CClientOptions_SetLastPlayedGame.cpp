// Candidate for 0x006CB8D0 CClientOptions::SetLastPlayedGame. Check: python tools/daocheck.py <this file>

class LastPlayedSink {
public:
    virtual void vfn00();
    virtual void vfn01();
    virtual void vfn02();
    virtual void vfn03();
    virtual void vfn04();
    virtual void vfn05();
    virtual void vfn06();
    virtual void vfn07();
    virtual void vfn08();
    virtual void vfn09();
    virtual void vfn10();
    virtual void vfn11();
    virtual void vfn12();
    virtual void vfn13();
    virtual void vfn14();
    virtual void vfn15();
    virtual void vfn16();
    virtual void vfn17();
    virtual void vfn18();
    virtual void vfn19();
    virtual void vfn20();
    virtual void SetPath(void* path);   // slot 21 (0x54)
};

class CClientOptions {
public:
    char pad0[0x1a0];
    LastPlayedSink field_1A0;
    void SaveToDragonAgeIni();
    void CopyToSaved(bool flag);
    static void __stdcall SetLastPlayedGame(void* path);
};

extern CClientOptions* g_ClientOptions;

// FUNCTION: 0x006CB8D0
void __stdcall CClientOptions::SetLastPlayedGame(void* path)
{
    CClientOptions* self = g_ClientOptions;
    if (self != 0) {
        self->field_1A0.SetPath(path);
        self->SaveToDragonAgeIni();
        self->CopyToSaved(true);
    }
}
