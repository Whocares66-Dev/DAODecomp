namespace Gff4 {

struct FlatRef {
    void* GetFieldPtr(void* field);
    void SetGenericRef(void* field, unsigned int a, unsigned int b);
};

}

// FUNCTION: 0x00A2AA80
void Gff4::FlatRef::SetGenericRef(void* field, unsigned int a, unsigned int b) {
    if (field != 0) {
        unsigned int flags = ((unsigned int*)field)[1];
        unsigned char hi = (unsigned char)(flags >> 29);
        if ((hi & 1) != 0) {
            if ((flags & 0xffff) == 0xffff) {
                unsigned int* p = (unsigned int*)GetFieldPtr(field);
                p[0] = a;
                p[1] = b;
            }
        }
    }
}
