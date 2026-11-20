struct Buffer { int pad[3]; int* pages; };
struct DataView {
    int pad[5];
    Buffer* buffer;
    unsigned FUN_009D75A0(unsigned);
    unsigned FUN_009D81E0(unsigned);
};
// FUNCTION: 0x009D81E0
unsigned DataView::FUN_009D81E0(unsigned index) {
    unsigned result = 0;
    unsigned end = FUN_009D75A0(index);
    if (index < end) {
        do {
            result = (unsigned)*(unsigned char*)(buffer->pages[index >> 12] + (index & 0xfff)) ^ result * 0x21;
            ++index;
        } while (index < end);
    }
    return result;
}