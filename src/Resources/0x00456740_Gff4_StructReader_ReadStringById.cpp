namespace Gff4 {
struct TemplateView { void* FindFieldById(); };
struct StructReader {
    void* ReadStringPtr(void* field, void* defaultValue);
    TemplateView* GetTemplateView(void* out, unsigned int id);
    void* ReadStringById(unsigned int id, void* defaultString);
};
}
// FUNCTION: 0x00456740
void* Gff4::StructReader::ReadStringById(unsigned int id, void* defaultString)
{
    struct B { int a, b, c, d; } buf;
    TemplateView* tv = GetTemplateView(&buf, id);
    void* f = tv->FindFieldById();
    return ReadStringPtr(f, defaultString);
}
