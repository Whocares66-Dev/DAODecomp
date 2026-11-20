struct PageTable {
    int pad0[3];
    unsigned char** pages;
};

struct Reader {
    PageTable* object;
    unsigned GetByte(unsigned index) const;
};

// FUNCTION: 0x0095DDF0
unsigned Reader::GetByte(unsigned index) const {
    unsigned i1 = index + 1;
    unsigned i2 = index + 2;
    unsigned i3 = index + 3;
    unsigned result = object->pages[i3 >> 12][i3 & 0xfff];
    result = (result << 8) | object->pages[i2 >> 12][i2 & 0xfff];
    result = (result << 8) | object->pages[i1 >> 12][i1 & 0xfff];
    result = (result << 8) | object->pages[index >> 12][index & 0xfff];
    return result;
}
