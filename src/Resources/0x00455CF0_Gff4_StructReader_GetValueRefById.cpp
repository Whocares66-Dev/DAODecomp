namespace Gff4 {
struct TemplateView {
    void* FindFieldById();
};
struct StructReader {
    unsigned int unk0;
    unsigned int unk4;
    void* dataPtr;
    TemplateView* GetTemplateView(void* out, unsigned int id);
    unsigned int* GetFieldTypeWord(unsigned int* out, void* field);
    unsigned int GetFieldRawDword(void* field);
    void* GetValueRefById(void* out, unsigned int fieldId);
};
}

// FUNCTION: 0x00455CF0
void* Gff4::StructReader::GetValueRefById(void* out, unsigned int fieldId)
{
    struct B { int a, b, c, d; } buf;
    TemplateView* tv = GetTemplateView(&buf, fieldId);
    void* f = tv->FindFieldById();
    unsigned int* tw = GetFieldTypeWord(&fieldId, f);
    unsigned int t = *tw;
    unsigned int raw = GetFieldRawDword(f);
    unsigned int* o = (unsigned int*)out;
    o[0] = unk0;
    o[1] = unk4;
    o[2] = raw;
    o[3] = t;
    return out;
}
