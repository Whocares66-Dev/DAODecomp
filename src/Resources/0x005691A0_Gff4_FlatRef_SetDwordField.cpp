namespace Gff4 {

struct FlatRef {
    void* GetFieldPtr(void* field);
    void SetDwordField(void* field, const unsigned int* v);
};

}

// FUNCTION: 0x005691A0
void Gff4::FlatRef::SetDwordField(void* field, const unsigned int* v) {
    if (field) {
        unsigned int* p = (unsigned int*)GetFieldPtr(field);
        *p = *v;
    }
}
