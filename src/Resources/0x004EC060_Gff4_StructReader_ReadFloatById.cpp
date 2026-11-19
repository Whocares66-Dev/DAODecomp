namespace Gff4 {
struct TemplateView {
    void* FindFieldById();
};
struct StructReader {
    char pad0[8];
    unsigned int typeIndex;
    void* dataPtr;
    TemplateView* GetTemplateView(void* out, unsigned int id);
    float ReadFloat(void* field, float* defaultValue);
    float ReadFloatById(unsigned int fieldId, float* defaultValue);
};
}

// FUNCTION: 0x004EC060
float Gff4::StructReader::ReadFloatById(unsigned int fieldId, float* defaultValue)
{
    struct B { int a, b, c, d; } buf;
    TemplateView* tv = GetTemplateView(&buf, fieldId);
    void* f = tv->FindFieldById();
    return ReadFloat(f, defaultValue);
}
