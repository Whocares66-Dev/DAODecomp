struct EventData {
    int id;
    int a;
    short b;
    char c;
    char d;
    char e;
    char f;
};

struct Holder {
    void FUN_00956140(void* who);
};

struct GFxCharacterX {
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
    virtual Holder* GetHolder();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual bool OnEvent(const EventData& ev);

    char pad[0x66];
    unsigned char flags6a;

    void Fn();
};

// FUNCTION: 0x0097B240
void GFxCharacterX::Fn()
{
    if (flags6a & 2) {
        GetHolder()->FUN_00956140(this);
    }
    EventData ev;
    ev.a = 0;
    ev.b = 0;
    ev.c = 0;
    ev.e = 0;
    ev.f = 0;
    ev.id = 4;
    ev.d = (char)0xff;
    OnEvent(ev);
}
