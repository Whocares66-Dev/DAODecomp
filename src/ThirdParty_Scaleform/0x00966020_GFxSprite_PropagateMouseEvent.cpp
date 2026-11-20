// Candidate for 0x00966020 GFxSprite::PropagateMouseEvent.
class GFxSprite;
struct MouseState {
    void FUN_009db020(unsigned int* src);
};
struct GFxSpriteTable {
    void (__fastcall *f0)(GFxSprite*);
    void (__fastcall *f1)(GFxSprite*, int);
};

class GFxSprite {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual bool vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2C();
    virtual void vf30();
    virtual void vf34();
    virtual void vf38();
    virtual void vf3C();
    virtual void vf40();
    virtual void vf44();
    virtual void vf48();
    virtual void vf4C();
    virtual void vf50();
    virtual void vf54();
    virtual void vf58();
    virtual void vf5C();
    virtual void vf60();
    virtual void vf64();
    virtual void vf68();
    virtual void OnEvent(unsigned int* ev);
    virtual void vf70();
    virtual void vf74();
    virtual void vf78();
    virtual void vf7C();
    virtual void vf80();
    virtual void PropagateMouseEvent(unsigned int* ev);

    int unk04;
    GFxSpriteTable* table;
    char pad[0xa4 - 0xc];
    MouseState mouseState;
};

// FUNCTION: 0x00966020
void GFxSprite::PropagateMouseEvent(unsigned int* ev)
{
    if (this) table->f0(this);
    if (!vf0C()) {
        table->f1(this, 0);
        return;
    }
    mouseState.FUN_009db020(ev);
    OnEvent(ev);
    table->f1(this, 0);
}
