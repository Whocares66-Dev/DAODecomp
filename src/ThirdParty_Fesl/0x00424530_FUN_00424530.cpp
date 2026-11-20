struct Node { int pad0; int key; Node* next; int value; };
struct Owner {
    int pad0[5]; unsigned count; int pad18[6]; Node* head; int pad34[2];
    int FUN_00424530(int key, unsigned index);
};
int FUN_00420510(int, int*, int);
// Calls the helper for each node when the destination and index are valid.
// FUNCTION: 0x00424530
int Owner::FUN_00424530(int key, unsigned index) {
    if (head != 0) {
        if (key == 0 || index < count) return 0;
        {
            Node* node = head;
            do {
                Node* next = node->next;
                FUN_00420510(node->key, &node->value, key);
                node = next;
            } while (node != 0);
            return key;
        }
    }
    return 0;
}

