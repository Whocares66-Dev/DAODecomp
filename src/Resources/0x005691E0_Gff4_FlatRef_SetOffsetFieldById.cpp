namespace Gff4 {

struct TemplateView {
    void* FindFieldById(unsigned int fieldId);
};

struct FlatRef {
    void* GetTemplateView(void* out);
    void SetOffsetField(void* field, unsigned int value);
    void SetOffsetFieldById(int fieldId, unsigned int offset);
};

}

// FUNCTION: 0x005691E0
void Gff4::FlatRef::SetOffsetFieldById(int fieldId, unsigned int offset) {
    int buf[4];
    SetOffsetField(((TemplateView*)GetTemplateView(buf))->FindFieldById(fieldId), offset);
}
