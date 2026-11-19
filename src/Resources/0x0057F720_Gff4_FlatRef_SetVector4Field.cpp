namespace Gff4 {

struct FlatRef {
    void* GetFieldPtr(void* field);
    void SetVector4Field(void* fieldRef, const float* value);
};

}

// FUNCTION: 0x0057F720
void Gff4::FlatRef::SetVector4Field(void* fieldRef, const float* value) {
    if (fieldRef != 0) {
        float* p = (float*)GetFieldPtr(fieldRef);
        if (p != value) {
            unsigned int* d = (unsigned int*)p;
            const unsigned int* s = (const unsigned int*)value;
            d[0] = s[0];
            d[1] = s[1];
            d[2] = s[2];
            d[3] = s[3];
        }
    }
}
