namespace Graphics {
class MaterialParameterBlock {
public:
    void WriteParameter(void* param, void* src, unsigned int bytes);
    void WriteVector4Parameter(void* param, const void* data);
};
}

// FUNCTION: 0x0050FEB0
void Graphics::MaterialParameterBlock::WriteVector4Parameter(void* param, const void* data)
{
    WriteParameter(param, (void*)data, 0x10);
}
