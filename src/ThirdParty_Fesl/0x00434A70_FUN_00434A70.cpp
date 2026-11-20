typedef void (__thiscall *Callback)(void*, int);

struct Stub { unsigned int GetDword_0x20(); };
struct Node {
    virtual void v0();
    virtual void v1(int a, int b);
    char pad4[0x2c];
    char list30[0x40];
    void* ptr70;
};

int FUN_0041E7E0(int a, int b, int c);
struct ListObj { void FUN_00438090(Callback callback, int arg); };
void FUN_00432030(void*, int);

// Dispatches a message code: zero goes to the node's virtual slot 1, otherwise forwards to the listener list.
struct Dispatcher {
    int unk0;
    Node* node;
    char pad8[0x14];
    int unk1C;
    void Run(Stub* s, int);
};

// FUNCTION: 0x00434A70
void Dispatcher::Run(Stub* s, int)
{
    unk1C = 0;
    unsigned int code = s->GetDword_0x20();
    if (code == 0) {
        node->v1(0xc, 0);
        return;
    }
    Node* n = node;
    if (code == 0xa0 || code == 0xa3)
        FUN_0041E7E0(0x41434354, 0x45525252, code);
    ((ListObj*)(n->ptr70 ? n->ptr70 : (void*)n->list30))->FUN_00438090((Callback)FUN_00432030, code);
}
