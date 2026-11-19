namespace Gff4 {
struct TemplateView { void* FindFieldById(); };
struct StructReader {
    char pad0[0x0];
    TemplateView* GetTemplateView(void* out, unsigned int id);
    void* ReadLocalisedString(void* out, void* descriptor, const void* defaultValue);
    void* GetLocalisedString(void* out, unsigned int fieldId, const void* defaultValue);
};
}

// FUNCTION: 0x0075C160
void* Gff4::StructReader::GetLocalisedString(void* out, unsigned int fieldId, const void* defaultValue)
{
    volatile int zero = 0;
    struct B { int a, b, c, d; } buf;
    TemplateView* tv = GetTemplateView(&buf, fieldId);
    void* f = tv->FindFieldById();
    ReadLocalisedString(out, f, defaultValue);
    return out;
}
