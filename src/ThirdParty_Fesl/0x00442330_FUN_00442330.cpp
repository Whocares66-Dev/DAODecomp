struct Node {
    Node* first;
    Node* next;
    int pad08[2];
    struct Inner { void FUN_004424E0(); } inner;
};
struct Owner {
    int pad[6];
    struct Inner { void FUN_0041CEC0(Node*, int); } inner;
    void FUN_00442330(Node* node);
};
// Recursively processes each linked node, invokes its embedded handlers, then releases it.\n// FUNCTION: 0x00442330
void Owner::FUN_00442330(Node* node)
{
    while (node) {
        FUN_00442330(node->first);
        Node* next = node->next;
        node->inner.FUN_004424E0();
        inner.FUN_0041CEC0(node, 0x28);
        node = next;
    }
}
