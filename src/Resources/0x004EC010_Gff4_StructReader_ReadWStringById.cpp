namespace Gff4 {
struct TemplateView { void* FindFieldById(); };
struct StructReader {
    char pad0[0x0];
    TemplateView* GetTemplateView(void* out, unsigned int id);
    void* ReadWString(void* out, void* field, void* defaultText);
    void* ReadWStringById(void* out, unsigned int fieldId, void* defaultText);
};
}

// FUNCTION: 0x004EC010
void* Gff4::StructReader::ReadWStringById(void* out, unsigned int fieldId, void* defaultText)
{
    struct B { int tag, a, b, c, d; } buf;
    buf.tag = 0;
    TemplateView* tv = GetTemplateView(&buf.a, fieldId);
    void* f = tv->FindFieldById();
    ReadWString(out, f, defaultText);
    return out;
}
