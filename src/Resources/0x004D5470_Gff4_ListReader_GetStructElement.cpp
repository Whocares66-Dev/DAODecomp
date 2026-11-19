namespace Gff4 {
struct ImageView;
class TemplateView {
public:
    int GetStructSize();
};
struct StructBuf {
    int a, b, c, d;
};
struct StructReader {
    unsigned int a, b, c, d;
    StructReader(unsigned int b_, unsigned int c_, unsigned int a_, unsigned int d_)
    {
        b = b_;
        c = c_;
        a = a_;
        d = d_;
        if (d_ > a_ + b_ || d_ <= a_) {
            a = 0;
            b = 0;
            d = 0;
        }
    }
};
class ListReader {
public:
    unsigned int unk0;
    unsigned int unk4;
    unsigned int unk8;
    unsigned int unkC;
    Gff4::ImageView* GetElementTemplateView(void* out);
    StructReader GetStructElement(unsigned int index);
};
}

// FUNCTION: 0x004D5470
Gff4::StructReader Gff4::ListReader::GetStructElement(unsigned int index)
{
    StructBuf buf;
    int size = ((TemplateView*)GetElementTemplateView(&buf))->GetStructSize();
    return StructReader(unk8, unkC, unk4, size * index + 4 + unk0);
}
