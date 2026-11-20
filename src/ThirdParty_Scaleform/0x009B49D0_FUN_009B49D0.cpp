struct StringNode { unsigned char state; unsigned char pad[3]; StringNode* next; void FUN_00983360(); };
struct StringBuffer { int pad[12]; int refs; };
struct StringObject { int pad0; StringNode* node; StringBuffer* buffer; bool FUN_00982E20(int value); };
struct FUN_00982E40 { void Run(int arg1, int arg2, int arg3); };

// Releases this string's shared buffer reference after validating its type.
// FUNCTION: 0x009B49D0
void FUN_009B49D0(StringObject* self) {
    if (!self->FUN_00982E20(8)) {
        ((FUN_00982E40*)self)->Run((int)"String", 0, 0);
        return;
    }
    int* buffer = (int*)self->buffer;
    int* adjusted;
    if (buffer != 0) {
        adjusted = (int*)((char*)buffer - 0x10);
    } else {
        adjusted = 0;
    }
    StringNode* node = self->node;
    if (node->state >= 5) {
        node->FUN_00983360();
    }
    node->state = 5;
    node->next = (StringNode*)adjusted[12];
    ++((int*)node->next)[3];
}
