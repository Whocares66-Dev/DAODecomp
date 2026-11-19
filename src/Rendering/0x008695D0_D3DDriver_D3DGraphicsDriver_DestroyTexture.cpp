namespace D3DDriver {
class D3DTexture {
public:
    virtual void Slot0(int flags);
    virtual int Slot1();
};

class D3DGraphicsDriver {
public:
    void DestroyTexture(D3DTexture* texture);
};
}

// FUNCTION: 0x008695D0
void D3DDriver::D3DGraphicsDriver::DestroyTexture(D3DTexture* texture)
{
    if (texture) {
        if (texture->Slot1() == 1) {
            texture->Slot0(1);
        } else if (texture->Slot1() == 2) {
            texture->Slot0(1);
        } else {
            texture->Slot0(1);
        }
    }
}
