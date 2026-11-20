class GImageInfo {
public:
    int pad0[7];
    int width;
    int height;
    void FUN_0090D3B0(void* texture);
    void SetTexture(void* texture, int width, int height);
};

// FUNCTION: 0x0090D440
void GImageInfo::SetTexture(void* texture, int width, int height)
{
    this->width = width;
    this->height = height;
    FUN_0090D3B0(texture);
}
