struct Interface {
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual void f3();
    virtual void f4(int, int);
    virtual void f5(int, int);
};
struct Data { Interface* object; int type; int unk8; bool enabled; };
// Dispatches two arguments to one of two virtual methods when enabled.
// FUNCTION: 0x00A08C00
void __fastcall FUN_00A08C00(Data* p, void*, int a, int b) { if (!p->enabled) return; bool special = p->type == 4 || p->type == 2 || p->type == 3; if (special) p->object->f5(a,b); else p->object->f4(a,b); }
