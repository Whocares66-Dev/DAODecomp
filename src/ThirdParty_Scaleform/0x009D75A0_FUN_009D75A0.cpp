__forceinline unsigned Skip(unsigned x) { unsigned char b; b = x; if (b & 1) return 2; return 1; }
struct PageTable { int pad[3]; unsigned char** pages; };
struct PagedByteReader { PageTable* table; unsigned Read(unsigned, int*); __declspec(noalias) unsigned FUN_0095DEE0(unsigned, unsigned*); unsigned FUN_0095E230(unsigned, void*); };
struct Decoder { PageTable* table; int decode(unsigned, unsigned*); };
// Skips the encoded records and returns the resulting byte offset.
// FUNCTION: 0x009D75A0
unsigned __fastcall FUN_009D75A0(char* self, void*, unsigned pos) {
    PagedByteReader* reader = (PagedByteReader*)(self + 0x14);
    unsigned count, value;
    char buffer[12];
    pos += reader->Read(pos, (int*)&count);
    pos += reader->Read(pos, (int*)&count);
    pos += reader->Read(pos, (int*)&count);
    pos += reader->Read(pos, (int*)&count);
    pos += ((Decoder*)reader)->decode(pos, &count);
    if (count) {
        unsigned char** pages = reader->table->pages;
        do {
            --count;
            pos += Skip(pages[pos >> 12][pos & 0xfff]);
            pos += Skip(pages[pos >> 12][pos & 0xfff]);
            pos += reader->FUN_0095DEE0(pos, &value);
            if (!(value & 1)) {
                value >>= 1;
                while (value--) pos += reader->FUN_0095E230(pos, buffer);
                
            }
        } while (count);
    }
    return pos;
}
