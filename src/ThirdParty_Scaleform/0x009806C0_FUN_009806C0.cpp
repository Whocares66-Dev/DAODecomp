struct Node { char pad[12]; int refs; };
struct Buffer { char pad[20]; Node node; Node* FUN_009803E0(char*, int); };
struct State { char* start; Buffer* buffer; };
int __stdcall FUN_0090E7B0(char**);
struct Object { State* state; Node** FUN_009806C0(Node**, int, int); };
// Selects a range of characters and returns a reference-counted node.
// FUNCTION: 0x009806C0
Node** Object::FUN_009806C0(Node** out, int first, int last) {
    if (first == last) {
        Buffer* __restrict b = state->buffer;
        Node* n = &b->node;
        ++n->refs;
        *out = n;
        return out;
    }
    int i = 0;
    char* pos = state->start;
    char* begin = pos;
    char* end = pos;
    do {
        if (i == first) begin = pos;
        int ok = FUN_0090E7B0(&pos);
        ++i;
        if (i == last) { end = pos; break; }
        if (!ok) { if (i < last) end = pos; break; }
    } while (true);
    if (end < begin) end = begin;
    Node* result = state->buffer->FUN_009803E0(begin, end - begin);
    ++result->refs;
    *out = result;
    return out;
}

