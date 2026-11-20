struct PageArray { char pad[12]; unsigned char** pages; };
struct Data {
    char pad[20]; PageArray* data;
    unsigned FUN_009D75A0(unsigned);
    bool FUN_009D8230(unsigned, Data*, unsigned);
};
// Compares two ranges in paged byte arrays.
// FUNCTION: 0x009D8230
bool Data::FUN_009D8230(unsigned end, Data* other, unsigned otherStart) {
    unsigned start = end;
    end = FUN_009D75A0(start);
    unsigned otherEnd = other->FUN_009D75A0(otherStart);
    if (end - start != otherEnd - otherStart) return false;
    if (start < end) {
        unsigned char** a = data->pages; ((Data* volatile&)other) = (Data*)((Data* volatile&)other)->data->pages;
        do {
            if (a[start >> 12][start & 0xfff] != ((unsigned char**)(Data* volatile&)other)[otherStart >> 12][otherStart & 0xfff]) return false;
            ++start;
            ++otherStart;
        } while (start < end);
    }
    return true;
}





