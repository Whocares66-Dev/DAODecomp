namespace Gff4 {

struct FlatRef {
    void* GetFieldPtr(void* field);
    void SetFloatField(void* field, const float* v);
};

}

// FUNCTION: 0x005691C0
void Gff4::FlatRef::SetFloatField(void* field, const float* v) {
    if (field != 0) {
        float* p = (float*)GetFieldPtr(field);
        *p = *v;
    }
}
