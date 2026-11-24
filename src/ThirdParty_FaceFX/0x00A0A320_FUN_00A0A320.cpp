namespace OC3Ent { namespace Face { void* __cdecl FxAlloc(unsigned int); } }

__forceinline int* init(int* node, int v, int* head, int prev) {
    if (node) { node[0] = v; node[1] = (int)head; node[2] = prev; }
    return node;
}

static struct {
    int* unk0;
    int unk4;
    // Appends a copied value to the circular list, creating its sentinel if necessary.
    // FUNCTION: 0x00A0A320
    __declspec(noinline) void FUN_00A0A320(int* value) {
        if (!unk0) {
            unk0 = (int*)OC3Ent::Face::FxAlloc(12);
            int* sentinel = unk0;
            if (sentinel) {
                sentinel[1] = 0;
                sentinel[2] = 0;
            }
            unk0[1] = (int)unk0;
            unk0[2] = (int)unk0;
        }
        int* head = unk0;
        int* node = (int*)OC3Ent::Face::FxAlloc(12);
        int v = *(volatile int*)value;
        int prev = head[2];
        node = init(node, v, head, prev);
        ((int*)node[2])[1] = (int)node;
        ((int*)node[1])[2] = (int)node;
        ++unk4;
    }
} instance;

void use(int* value) { instance.FUN_00A0A320(value); }




