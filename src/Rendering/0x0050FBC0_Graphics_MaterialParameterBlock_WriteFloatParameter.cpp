namespace Graphics {
class MaterialParameterBlock {
public:
    void WriteParameter(void* param, void* src, unsigned int bytes);
    void WriteFloatParameter(void* param, void* src);
};
}

// FUNCTION: 0x0050FBC0
void Graphics::MaterialParameterBlock::WriteFloatParameter(void* param, void* src)
{
    WriteParameter(param, src, 4);
}
