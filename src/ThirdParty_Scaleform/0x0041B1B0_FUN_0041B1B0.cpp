struct Node {
    int value;
    Node* next;
};

struct FUN_0041B1B0 {
    int unk0;
    int unk4;
    Node* head;

    void Insert(Node* node);
};

// FUNCTION: 0x0041B1B0
void FUN_0041B1B0::Insert(Node* node) {
    node->value = 0;
    node->next = head;
    head = node;
}

