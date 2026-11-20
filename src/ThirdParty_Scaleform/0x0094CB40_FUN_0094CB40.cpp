class GFxConstShapeWithStyles {
public:
    int pad0[14];
    unsigned field38;
    unsigned field3C;
    unsigned field40;
    unsigned field44;
    void vfunction13(void* param);
};

// FUNCTION: 0x0094CB40
void GFxConstShapeWithStyles::vfunction13(void* param)
{
    unsigned* out = (unsigned*)param;
    out[1] = field38;
    out[2] = field3C;
    out[18] = field40;
    out[19] = field44;
}
