struct Node;
struct Node { int pad[6]; Node* unk18; };
struct Obj {
    int pad0[14];
    Node sentinel;
    int FUN_009DF4E0(int, int, Node*);
    int FUN_009DF5D0(int, int);
};

// FUNCTION: 0x009DF5D0
int Obj::FUN_009DF5D0(int param_1, int param_2) {
    Node* p = sentinel.unk18;
    if (p != &sentinel) {
        do {
            Node* next = p->unk18;
            int result = FUN_009DF4E0(param_1, param_2, p);
            if (result) return result;
            p = next;
        } while (p != &sentinel);
    }
    return 0;
}
