namespace D3DDriver {

class D3DGraphicsDriver {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10();
    virtual void Slot11();
    virtual void SetClearColor(float r, float g, float b, float a);
    int pad0[0x100 / 4];
    unsigned int clearColor;  // +0x104
};

}

// FUNCTION: 0x00868490
void D3DDriver::D3DGraphicsDriver::SetClearColor(float r, float g, float b, float a)
{
    unsigned int ur = (unsigned int)(r * 255.0);
    unsigned int ua = (unsigned int)(a * 255.0);
    unsigned int ug = (unsigned int)(g * 255.0);
    unsigned int ub = (unsigned int)(b * 255.0);
    unsigned int v = (ur & 0xff) | ((ua & 0xff) << 8);
    v = (v << 8) | (ug & 0xff);
    v = (v << 8) | (ub & 0xff);
    clearColor = v;
}
