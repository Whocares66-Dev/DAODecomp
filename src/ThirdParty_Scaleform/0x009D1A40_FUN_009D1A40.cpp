struct Data { char pad[0x1b4]; unsigned count; char pad2[8]; int* pages; };
struct Buffer { unsigned short* data; void FUN_009D1820(int n); };
struct Obj { int state; int param; char pad[0x0c]; Buffer buffer; int count; void FUN_009D1A40(int a, Data* data); };
// Appends three 16-bit values from each paged record to the buffer.
// FUNCTION: 0x009D1A40
void Obj::FUN_009D1A40(int a, Data* data) {
    int pos = count;
    if (pos == 0) { param = a; state = 1; }
    unsigned n = data->count;
    buffer.FUN_009D1820(pos + n * 3);
    unsigned i = 0;
    if (n > 0) {
        do {
            int record = data->pages[i >> 10] + (i & 0x3ff) * 12;
            buffer.data[pos++] = *(unsigned short*)record;
            buffer.data[pos++] = *(unsigned short*)(record + 4);
            buffer.data[pos++] = *(unsigned short*)(record + 8);
            ++i;
        } while (i < n);
    }
}
