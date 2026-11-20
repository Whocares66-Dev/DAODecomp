struct FindNode {
    FindNode* prev;
    FindNode* next;
    FindNode* key;
};
struct ListHead { FindNode* prev; FindNode* next; };

FindNode* FUN_009DC920(FindNode* node, int key);

struct NodeList {
    char pad[0x2c];
    ListHead sentinel;
    void FUN_009DF780(FindNode* node);
    void FUN_009DFCB0(int key);
};

// FUNCTION: 0x009DFCB0
void NodeList::FUN_009DFCB0(int key) {
    FindNode* head = (FindNode*)((char*)this + 0x2c);
    FindNode* node = head->next;
    while (node != head) {
        FindNode* next = node->next;
        if (FUN_009DC920(node->key, key)) {
            FUN_009DF780(node);
            node->prev->next = node->next;
            node->next->prev = node->prev;
            node->next = head->next;
            node->prev = head;
            head->next->prev = node;
            head->next = node;
        }
        node = next;
    }
}
