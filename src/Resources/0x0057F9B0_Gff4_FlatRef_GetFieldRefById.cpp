namespace Gff4 {

struct FieldInfo {
    unsigned int unk0;
    unsigned short word4;
    unsigned short unk6;
    int dword8;
};

struct TemplateView {
    FieldInfo* FindFieldById(unsigned int fieldId);
};

struct FlatRef {
    unsigned int file;
    int offset;
    unsigned int field8;
    void* Set(unsigned int file, unsigned int index, unsigned int offset);
    void* GetTemplateView(void* out);
    void* GetFieldRefById(void* out, unsigned int key);
};

}

// FUNCTION: 0x0057F9B0
void* Gff4::FlatRef::GetFieldRefById(void* out, unsigned int key) {
    int local[4];
    FieldInfo* field = ((TemplateView*)GetTemplateView(local))->FindFieldById(key);
    if (field != 0) {
        ((FlatRef*)out)->Set(file, field->word4, field->dword8 + field8);
        return out;
    }
    ((FlatRef*)out)->Set(file, 0, 0);
    return out;
}
