namespace Gff4 {

struct TemplateView {
    void* FindFieldById(unsigned int fieldId);
};

struct FlatRef {
    void* GetTemplateView(void* out);
    void SetVector4Field(void* field, const float* v);
    void SetVector4FieldById(unsigned int fieldId, const float* v);
};

}

// FUNCTION: 0x00569450
void Gff4::FlatRef::SetVector4FieldById(unsigned int fieldId, const float* v) {
    int out[4];
    SetVector4Field(((Gff4::TemplateView*)GetTemplateView(out))->FindFieldById(fieldId), v);
}
