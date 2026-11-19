// Candidate for 0x004F2530 Renderer::ShaderControlBooleans::GetData. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace Renderer {
class ShaderControlBooleans {
public:
    void GetData(void** outData, unsigned int* outSize);
private:
    int pad0[5];
    unsigned int values[6];
};
}

// FUNCTION: 0x004F2530
void Renderer::ShaderControlBooleans::GetData(void** outData, unsigned int* outSize)
{
    *outData = values;
    *outSize = 0x18;
}
