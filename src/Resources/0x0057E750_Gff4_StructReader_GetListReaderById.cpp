namespace Gff4 {
struct TemplateView { void* FindFieldById(); };
struct StructReader {
    char pad0[0xC];
    void* dataPtr;
    TemplateView* GetTemplateView(void* out, unsigned int id);
    void* MakeListReader(void* out, void* valueRef);
    void* GetListReaderById(void* out, unsigned int id);
};
}

// FUNCTION: 0x0057E750
void* Gff4::StructReader::GetListReaderById(void* out, unsigned int id)
{
    struct B { int a, b, c, d; } buf;
    TemplateView* tv = GetTemplateView(&buf, id);
    void* f = tv->FindFieldById();
    MakeListReader(out, f);
    return out;
}
