typedef void (__thiscall *Callback)(void*);
struct List;
struct Item {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8();
    virtual int GetKind();
    virtual void v10();
    virtual int Run();
};
struct Registry {
    int unk00;
    Item** items;
    void FUN_00433210(Callback callback);
};
struct Owner {
    virtual void v0();
    virtual void Done(int a, int b);
};
struct Provider {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13();
    virtual List* GetList();
};
struct Globals {
    char pad[0x48];
    Registry reg;
};
extern Provider* DAT_00C1DA08;
extern Globals* DAT_00C1DA20;

void __fastcall FUN_0041F5C0(List* list);
unsigned __fastcall FUN_00433250(Registry* self);
void __fastcall FUN_00442700(void*);

// FUNCTION: 0x00433370
int __fastcall FUN_00433370(Owner* self)
{
    FUN_0041F5C0(DAT_00C1DA08->GetList());
    Registry* reg = &DAT_00C1DA20->reg;
    reg->FUN_00433210((Callback)FUN_00442700);
    for (unsigned i = 0; i < FUN_00433250(reg); ++i) {
        Item* it = reg->items[i];
        if (it->GetKind() == 5)
            return it->Run();
    }
    self->Done(0, 0);
    return 0;
}
