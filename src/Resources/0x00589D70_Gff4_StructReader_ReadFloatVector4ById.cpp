namespace Gff4 {
struct TemplateView { void* FindFieldById(unsigned int fieldId); };
struct StructReader {
    char pad0[0xC];
    void* dataPtr;
    TemplateView* GetTemplateView(void* out);
    void* ReadFloatVector4(void* out, void* field, void* defaultValue);
    void* ReadFloatVector4ById(void* out, unsigned int id, void* defaultValue);
};
}

// FUNCTION: 0x00589D70
void* Gff4::StructReader::ReadFloatVector4ById(void* out, unsigned int id, void* defaultValue)
{
    struct B { int a, b, c, d; } buf;
    ReadFloatVector4(out, GetTemplateView(&buf)->FindFieldById(id), defaultValue);
    return out;
}
