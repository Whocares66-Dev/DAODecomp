struct Buffer { char pad0[0x15]; unsigned char flag; char pad16[0x12]; int cursor; int end; char pad30[4]; unsigned char* data; void FUN_00915C40(int n); };
struct Reader { char pad0[0x30]; Buffer embedded; char pad310[0x310 - 0x30 - sizeof(Buffer)]; Buffer* current; unsigned int FUN_009101C0(); };
// Reads four bytes from the active stream in little-endian order.
// FUNCTION: 0x009101C0
unsigned int Reader::FUN_009101C0() {
    Buffer* b = current;
    if (!b) b = &embedded;
    b->flag = 0;
    if (b->end - b->cursor < 4) b->FUN_00915C40(4);
    int pos = b->cursor;
    unsigned char* data = b->data;
    unsigned char* p = data + pos;
    unsigned int value = (((p[3] << 8) | p[2]) << 16) | (b->data[pos + 1] << 8) | b->data[pos];
    b->cursor = pos + 4;
    return value;
}
