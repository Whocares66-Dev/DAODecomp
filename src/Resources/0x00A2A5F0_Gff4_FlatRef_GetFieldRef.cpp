namespace Gff4 {

struct File;

struct FieldRef {
    int unk0;
    unsigned short index;
    unsigned short unk6;
    unsigned int offset;
};

struct FlatRef {
    File* file;
    int offset;
    unsigned int field8;
    void* Set(unsigned int file, unsigned int index, unsigned int offset);
    void* GetFieldRef(void* out, void* field);
};

}

// FUNCTION: 0x00A2A5F0
void* Gff4::FlatRef::GetFieldRef(void* out, void* field) {
    if (field) {
        FieldRef* f = (FieldRef*)field;
        unsigned int off = f->offset + field8;
        ((FlatRef*)out)->Set((unsigned int)file, f->index, off);
        return out;
    }
    *(int*)out = 0;
    return out;
}
