namespace NXU {

class Cooking {
public:
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
};

void CloseCooking(void);

}

extern NXU::Cooking* DAT_00c3ec28;

// FUNCTION: 0x008D8A50
void NXU::CloseCooking(void)
{
    NXU::Cooking* p = DAT_00c3ec28;
    if (p != 0) {
        p->vf4();
    }
}
