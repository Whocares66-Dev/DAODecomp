struct Aux { char pad0[0x10]; Aux* next10; char pad14[8]; unsigned short w1c; };
struct Node {
    Node* next;   // +0
    Node* prev;   // +4
    Aux* aux;     // +8
    Node* link0c;
    Node* link10;
    Node* link14;
    Node* link18;
    int unk1C;
    unsigned short flags; // +0x20
    unsigned short pad22;
    unsigned short w24;
};
struct Owner {
    char pad0[0x28];
    Node* freeNodes;   // +28
    Node* listHead;    // +2c (sentinel, next at +0, prev at +4)
    Node* listTail;    // +30
    int count;         // +34
    char pad38[0x6c - 0x38];
    Aux* freeAux;      // +6c
    void FUN_009DF780(Node* n);
    void FUN_009DF860(Node* first, Node* last, unsigned int v16);
};

// FUNCTION: 0x009DF860
void Owner::FUN_009DF860(Node* first, Node* last, unsigned int v16)
{
    unsigned short v = (unsigned short)v16;
    Node* n = first;
    Node* nx;
    do {
        nx = n->link10;
        FUN_009DF780(n);
        if (n != first) {
            Aux* a = n->aux;
            a->next10 = freeAux;
            freeAux = a;
            n->next->prev = n->prev;
            n->prev->next = n->next;
            count--;
            if (!(n->flags & 0x4000)) {
                n->link14->link18 = n->link18;
                n->link18->link14 = n->link14;
            }
            n->link0c->link10 = n->link10;
            n->link10->link0c = n->link0c;
            n->prev = freeNodes;
            freeNodes = n;
        }
        if (n == last) break;
        n = nx;
    } while (true);
    first->w24 = v;
    first->aux->w1c = v;
    Node* head = (Node*)&listHead;
    first->next->prev = first->prev;
    first->prev->next = first->next;
    first->prev = head->prev;
    first->next = head;
    head->prev->next = first;
    head->prev = first;
}
