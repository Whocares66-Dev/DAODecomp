namespace Gff4 {

struct FlatFile;

struct FlatRef {
    FlatFile* file;
    int offset;
    unsigned int field8;
    void* GetFieldPtr(void* field);
    void SetOffsetField(void* field, unsigned int value);
};

}

// FUNCTION: 0x00A2AA30
void Gff4::FlatRef::SetOffsetField(void* field, unsigned int value) {
    if (field) {
        unsigned int flags = *(unsigned int*)((char*)field + 4);
        bool a = ((flags >> 0x1d) & 1) != 0;
        if (!a) {
            a = ((flags >> 0x1f) & 1) != 0;
            if (!a) {
                if ((flags & 0xffff) != 0xe) return;
            }
        }
        if ((flags & 0xffff) == 0xffff) {
            unsigned char s = (unsigned char)((flags >> 0x1f) & 1);
            if (!s) return;
        }
        unsigned int* p = (unsigned int*)GetFieldPtr(field);
        *p = value;
    }
}
