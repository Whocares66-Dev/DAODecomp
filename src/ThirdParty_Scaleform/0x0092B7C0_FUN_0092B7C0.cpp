namespace GMemory { void __stdcall Free(void*); }
struct Data { int refs; char flag; };
struct Node;
struct NodeOps { void (__thiscall *first)(Node*); void (__fastcall *second)(Node*, int); };
struct Node { int unk0; int unk4; NodeOps* ops; };
struct State { Data* data; Node* node; };
// Releases unused data and returns a retained node.
// FUNCTION: 0x0092B7C0
Node** __fastcall FUN_0092B7C0(State* self, void*, Node** out) {
    if (self->node && !self->data->flag) {
        Data* data = self->data;
        if (data && --data->refs == 0) GMemory::Free(data);
        self->data = 0;
        self->node = 0;
    }
    Node* node = self->node;
    if (node) { node->ops->first(node); node->ops->first(node); }
    *out = node;
    if (node) node->ops->second(node, 0);
    return out;
}

