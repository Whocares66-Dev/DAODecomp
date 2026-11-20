template<class T> struct GArrayDataBase {
    T* data;
    unsigned size;
    unsigned capacity;
    void Resize(unsigned);
};
struct Node { int entries[32]; Node* next; };
struct State { int* current; Node* last; int* end; int* previous; GArrayDataBase<Node*> array; Node* freeNodes; };
// Removes the last entry or returns the last array block to the free list.
// FUNCTION: 0x00936220
void __fastcall FUN_00936220(State* s) {
    if (s->array.size > 1) {
        GArrayDataBase<Node*>* a = &s->array;
        Node* node = a->data[a->size - 1];
        node->next = s->freeNodes;
        s->freeNodes = node;
        a->Resize(a->size - 1);
        node = a->data[a->size - 1];
        s->last = node;
        s->end = s->last->entries + 32;
        s->current = s->end - 1;
        if (s->array.size > 1)
            s->previous = a->data[s->array.size - 2]->entries + 31;
        else
            s->previous = s->last->entries;
    } else {
        ++s->current;
        if (s->current) *s->current = 0;
    }
}




