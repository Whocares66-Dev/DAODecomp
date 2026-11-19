namespace D3DDriver {
class D3DTexture2D {
public:
    virtual void vf00();
    virtual void ReleaseForReset(int arg);
    virtual void OnDeviceReset();
    virtual void OnDeviceLost(int arg);
    int pad0[8];
    int poolOrKind;
};
}

// FUNCTION: 0x00874B30
void D3DDriver::D3DTexture2D::ReleaseForReset(int arg)
{
    if (poolOrKind != 1) {
        OnDeviceLost(arg);
    }
}
