namespace Gff4 {
struct TemplateView { void* FindFieldById(unsigned int id); };
struct StructReader {
    char pad0[0xC];
    void* dataPtr;
    TemplateView* GetTemplateView(void* out);
    void* ReadVector4(void* out, void* field, void* defaultValue);
    void* ReadVector4ById(void* out, unsigned int fieldId, void* defaultValue);
};
}

// FUNCTION: 0x0058D060
void* Gff4::StructReader::ReadVector4ById(void* out, unsigned int fieldId, void* defaultValue)
{
    struct B { int a, b, c, d; } buf;
    ReadVector4(out, GetTemplateView(&buf)->FindFieldById(fieldId), defaultValue);
    return out;
}
