typedef struct {
    virtual void unk00();
    virtual void unk04();
    void* next;
} Node;
typedef struct {
    int unk00;
    Node* first;
} List;
// Calls the second virtual method on each node in the list.
// FUNCTION: 0x0041F5C0
void __fastcall FUN_0041F5C0(List* list)
{
    for (Node* node = list->first; node; node = static_cast<Node*>(node->next))
        node->unk04();
}
