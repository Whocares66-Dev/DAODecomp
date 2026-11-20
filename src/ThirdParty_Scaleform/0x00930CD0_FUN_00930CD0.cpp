struct GFxRes {
    char pad[0xE4];
    bool flag;
};

struct GFxProvider {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual GFxRes* GetRes();
};

struct GFxHolder {
    char pad[0x74];
    GFxProvider* provider;
    bool GetFlag();
};

// FUNCTION: 0x00930CD0
bool GFxHolder::GetFlag()
{
    return provider->GetRes()->flag;
}
