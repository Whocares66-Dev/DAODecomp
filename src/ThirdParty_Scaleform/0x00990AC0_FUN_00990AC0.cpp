class GFxTextDocView {
public:
    char pad0[0x14e];
    unsigned char unk14E;
    void vfunction2(unsigned flags);
};

// FUNCTION: 0x00990AC0
void GFxTextDocView::vfunction2(unsigned flags)
{
    if ((flags & 0x100) != 0)
        unk14E |= 2;
    else
        unk14E |= 1;
}
