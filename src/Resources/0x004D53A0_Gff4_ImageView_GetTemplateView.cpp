namespace Gff4 {

struct TemplateOut {
    void FUN_004D5070(unsigned int a, unsigned int b, unsigned int c, unsigned int d);
};

struct ImageView {
    unsigned int unk0;
    unsigned int unk4;
    void* GetTemplateView(void* out, unsigned int index);
};

}

// FUNCTION: 0x004D53A0
void* Gff4::ImageView::GetTemplateView(void* out, unsigned int index)
{
    unsigned int base = unk0;
    unsigned int p = base + (index << 4) + 0x1c;
    unsigned int e = 0;
    if (p != 0) {
        e = ((unsigned int*)p)[2] + base;
    }
    ((TemplateOut*)out)->FUN_004D5070(base, unk4, p, e);
    return out;
}
