namespace Graphics {
class IMemoryFootprint {
public:
    ~IMemoryFootprint();
};

class TemplateShaderParam {
public:
    virtual ~TemplateShaderParam();
};
}

// FUNCTION: 0x0050FBB0
Graphics::TemplateShaderParam::~TemplateShaderParam()
{
    ((Graphics::IMemoryFootprint*)this)->~IMemoryFootprint();
}
