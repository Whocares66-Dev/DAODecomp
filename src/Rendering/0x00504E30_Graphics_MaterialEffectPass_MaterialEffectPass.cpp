namespace std {
template<class T> struct vector {
    void _Tidy() throw();
    ~vector() { _Tidy(); }
    void push_back(const T& v);
};
}

namespace Renderer {
class FrameBufferEffect {
public:
    virtual ~FrameBufferEffect();
    void* FindStage(void* name);
};
}

namespace Graphics {

class MaterialPass {
public:
    virtual ~MaterialPass();
private:
    int pad0[24];                                  // 0x04..0x63
    bool field_0x64;                               // 0x64
};

class MaterialEffectPass : public MaterialPass {
public:
    virtual ~MaterialEffectPass();
private:
    int pad1[43];                                  // 0x68..0x113
    Renderer::FrameBufferEffect* field_0x114;      // 0x114
    std::vector<unsigned int> stages;              // 0x118
};

}

// FUNCTION: 0x00504E30
Graphics::MaterialEffectPass::~MaterialEffectPass()
{
    if (field_0x114 != 0) {
        delete field_0x114;
        field_0x114 = 0;
    }
}
