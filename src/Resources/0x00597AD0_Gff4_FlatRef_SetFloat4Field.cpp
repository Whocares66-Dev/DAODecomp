namespace Gff4 {

struct FlatRef {
    void* GetFieldPtr(void* field);
    void SetFloat4Field(void* field, const float* src);
};

}

// FUNCTION: 0x00597AD0
void Gff4::FlatRef::SetFloat4Field(void* field, const float* src) {
    if (field) {
        float* p = (float*)GetFieldPtr(field);
        p[0] = src[0];
        p[1] = src[1];
        p[2] = src[2];
        p[3] = src[3];
    }
}
