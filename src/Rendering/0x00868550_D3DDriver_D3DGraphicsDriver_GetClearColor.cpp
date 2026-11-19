namespace D3DDriver {
class D3DGraphicsDriver {
public:
    int pad0[0x104 / 4];
    unsigned int clearColor;
    void GetClearColor(float* r, float* g, float* b, float* a);
};
}

// FUNCTION: 0x00868550
void D3DDriver::D3DGraphicsDriver::GetClearColor(float* r, float* g, float* b, float* a)
{
    *r = (float)*((unsigned char*)&clearColor + 2);
    *g = (float)*((unsigned char*)&clearColor + 1);
    *b = (float)*((unsigned char*)&clearColor + 0);
    *a = (float)*((unsigned char*)&clearColor + 3);
}
