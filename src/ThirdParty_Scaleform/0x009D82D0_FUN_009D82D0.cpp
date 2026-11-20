struct Pages { int pad[3]; unsigned char** pages; };
typedef struct {
    int pad0[4]; Pages* data; int pad14[29]; unsigned offset;
    void FUN_009D82D0(int a, int b, int c);
} ObjectData;
// Writes three 16-bit values into paged storage at the current offset.
// FUNCTION: 0x009D82D0
void ObjectData::FUN_009D82D0(int a, int b, int c) {
    unsigned pos = offset + 4;
    data->pages[pos >> 12][pos & 0xfff] = (char)a;
    ++pos;
    data->pages[pos >> 12][pos & 0xfff] = (char)(a >> 8);
    pos = offset + 6;
    data->pages[pos >> 12][pos & 0xfff] = (char)b;
    ++pos;
    data->pages[pos >> 12][pos & 0xfff] = (char)(b >> 8);
    pos = offset + 8;
    data->pages[pos >> 12][pos & 0xfff] = (char)c;
    ++pos;
    data->pages[pos >> 12][pos & 0xfff] = (char)(c >> 8);
}




