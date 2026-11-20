struct FeslBuffer { char pad0[4]; unsigned char* data; char pad8[0x400]; unsigned size; char pad40c[4]; unsigned pos; int error; };
struct FeslReader { char pad0[4]; FeslBuffer* buffer; void FUN_00436C50(int* out); };
// Reads a big-endian four-byte value and adjusts its sign bias.
// FUNCTION: 0x00436C50
void FeslReader::FUN_00436C50(int* out) {
    __int64 value = 0;
    FeslBuffer* b = buffer;
    if (*(volatile unsigned*)&b->pos + 4 > b->size) b->error = -1004;
    else {
        unsigned char* data = b->data;
        if (!b->error) {
            value = (__int64)data[b->pos++] << 24;
            value |= (__int64)data[b->pos++] << 16;
            value |= (__int64)data[b->pos++] << 8;
            value |= (__int64)data[b->pos++];
        }
    }
    if ((unsigned __int64)value >= 0x80000000ui64) { *out = (int)(value - 0x80000000ui64); return; }
    *out = (int)(value + 0x80000000ui64);
}



