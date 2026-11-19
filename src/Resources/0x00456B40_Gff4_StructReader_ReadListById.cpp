namespace Gff4 {
struct TemplateView { void* FindFieldById(); };
struct StructReader {
    char pad0[0xC];
    void* dataPtr;
    TemplateView* GetTemplateView(void* out, unsigned int id);
    void* ReadList(void* out, void* field);
    void* ReadListById(void* out, unsigned int fieldId);
};
}

// FUNCTION: 0x00456B40
void* Gff4::StructReader::ReadListById(void* out, unsigned int fieldId)
{
    struct B { int a, b, c, d; } buf;
    TemplateView* tv = GetTemplateView(&buf, fieldId);
    void* f = tv->FindFieldById();
    ReadList(out, f);
    return out;
}
