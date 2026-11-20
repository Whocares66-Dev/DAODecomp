struct Node;
struct Link { char pad[16]; Node* node; };
struct Node {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10();
    virtual bool test(int, int, int);
    Link* next;
};
// Searches the linked nodes using their virtual predicate.
// FUNCTION: 0x0099B600
Link* __fastcall FUN_0099B600(Node* p, void*, int a, int b) {
    while (p) {
        if (p->test(a, b, 0)) return (Link*)((char*)p - 16);
        Link* next = p->next;
        p = next ? (Node*)((char*)next + 16) : 0;
    }
    return 0;
}
