namespace Gff4 {

struct FlatRef {
    void* GetFieldPtr(void* field);
    void SetDword4Field(void* field, const unsigned int* v);
};

}

// FUNCTION: 0x00597A60
void Gff4::FlatRef::SetDword4Field(void* field, const unsigned int* v) {
    if (field) {
        unsigned int* p = (unsigned int*)GetFieldPtr(field);
        p[0] = v[0];
        p[1] = v[1];
        p[2] = v[2];
        p[3] = v[3];
    }
}
