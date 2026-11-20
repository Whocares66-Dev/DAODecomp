struct Node { Node* next; Node* prev; int unk8; Node* link; };
struct Guard { bool Check(Node*); };
struct Owner { int pad[470]; Node sentinel; bool Move(Guard*, Node*); };

// Tests the node before moving its link into this object's list.
// FUNCTION: 0x00972E30
bool Owner::Move(Guard* guard, Node* node) {
    if (guard->Check(node)) {
        Node* p = node->link;
        Node* head = &sentinel;
        p->next->prev = p->prev;
        p->prev->next = p->next;
        p->next = head->next;
        p->prev = head;
        head->next->prev = p;
        head->next = p;
        return true;
    }
    return false;
}
