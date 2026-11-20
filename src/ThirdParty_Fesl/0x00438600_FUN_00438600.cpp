struct Node { Node* child; Node* next; };
void __stdcall FUN_0041CEC0(Node* p, unsigned count);
struct Range { int pad; Node* begin; Node* end; unsigned count; void Clear(Node*, unsigned); };
struct FUN_00438600_context {
    int pad0[6];
    Node* head;
    Range range;
    void FUN_00438600(Node* node);
};
void __thiscall Range::Clear(Node* p, unsigned count) { FUN_0041CEC0(p, count); }
// FUNCTION: 0x00438600
void FUN_00438600_context::FUN_00438600(Node* param_1) {
    while (param_1 != 0) {
        FUN_00438600(param_1->child);
        Node* next = param_1->next;
        if (param_1 < range.begin || param_1 >= range.end) {
            range.Clear(param_1, range.count);
            param_1 = next;
        } else {
            param_1->child = head;
            head = param_1;
            param_1 = next;
        }
    }
}

