namespace Gff4 {

struct FlatRef {
    unsigned int file;
    unsigned int index;
    unsigned int offset;
    void* Set(unsigned int file, unsigned int index, unsigned int offset);
};

}

// FUNCTION: 0x00A2A3F0
void* Gff4::FlatRef::Set(unsigned int file, unsigned int index, unsigned int offset) {
    this->file = file;
    this->index = index;
    this->offset = offset;
    return this;
}
