namespace Gff4 {

struct TemplateView {
    void* FindFieldById(unsigned int fieldId);
};

struct FlatRef {
    void* GetTemplateView(void* out);
    void* GetFieldRef(void* out, void* field);
    void* GetFieldRefById(void* out, unsigned int key);
};

}

// FUNCTION: 0x007B1910
void* Gff4::FlatRef::GetFieldRefById(void* out, unsigned int key) {
    int buf[4];
    void* field = ((TemplateView*)GetTemplateView(buf))->FindFieldById(key);
    GetFieldRef(out, field);
    return out;
}
