namespace Gff4 {

struct FlatFile {
    int AddString(void* name);
};

struct TemplateView {
    void* FindFieldById(unsigned int fieldId);
};

struct FlatRef {
    FlatFile* file;
    int offset;
    unsigned int field8;
    void* GetTemplateView(void* out);
    void SetOffsetField(void* field, unsigned int value);
    void SetStringField(unsigned int fieldId, void* text);
};

}

// FUNCTION: 0x0056CC70
void Gff4::FlatRef::SetStringField(unsigned int fieldId, void* text) {
    unsigned int buf[4];
    void* field = ((TemplateView*)GetTemplateView(buf))->FindFieldById(fieldId);
    void* s;
    if (*(unsigned int*)((char*)text + 0x18) >= 8) {
        s = *(void**)((char*)text + 4);
    } else {
        s = (char*)text + 4;
    }
    if (field) {
        unsigned int off = file->AddString(&s);
        SetOffsetField(field, off);
    }
}
