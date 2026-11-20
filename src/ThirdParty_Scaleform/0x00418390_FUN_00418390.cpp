struct Node { int unk0; Node* previous; Node* next; };
struct List { int pad[6]; Node* head; Node* tail; void FUN_00418390(Node* node); };
// Inserts a node at the tail of a doubly linked list.
// FUNCTION: 0x00418390
void List::FUN_00418390(Node* node) {
    if (tail) {
        node->next = tail;
        tail->previous = node;
        node->previous = 0;
        tail = node;
    } else {
        node->next = 0;
        node->previous = 0;
        head = node;
        tail = node;
    }
}
