namespace Gff4 {
struct TemplateView { void* FindFieldById(); };
struct StructReader {
    char pad0[0xC];
    void* dataPtr;
    TemplateView* GetTemplateView(void* out, unsigned int id);
    void GetStructField(void* out, void* field);
    void* ReadStructById(void* out, unsigned int id);
};
}

// FUNCTION: 0x0057E6A0
void* Gff4::StructReader::ReadStructById(void* out, unsigned int id)
{
    struct B { int a, b, c, d; } buf;
    TemplateView* tv = GetTemplateView(&buf, id);
    void* f = tv->FindFieldById();
    GetStructField(out, f);
    return out;
}
