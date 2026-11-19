namespace Gff4 {
struct TemplateView { void* FindFieldById(); };
struct StructReader {
    TemplateView* GetTemplateView(void* out, unsigned int id);
    unsigned char ReadByte(void* field, unsigned char* defaultValue);
    unsigned char ReadByteById(unsigned int fieldId, unsigned char* defaultValue);
};
}
// FUNCTION: 0x004EC0A0
unsigned char Gff4::StructReader::ReadByteById(unsigned int fieldId, unsigned char* defaultValue)
{
    struct B { int a, b, c, d; } buf;
    TemplateView* tv = GetTemplateView(&buf, fieldId);
    void* f = tv->FindFieldById();
    return ReadByte(f, defaultValue);
}
