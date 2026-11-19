namespace Renderer {
struct ShaderParameter {
    int unk0;
};

namespace std_stub {}

}

namespace std {
template <class T>
struct vector {
    void push_back(const T& v);
};
}

namespace Renderer {
class Renderer {
public:
    int pad0[0x2C / 4];
    std::vector<ShaderParameter> shaderParams;
    void QueueScreenshot(const ShaderParameter& param);
};
}

// FUNCTION: 0x0045A4F0
void Renderer::Renderer::QueueScreenshot(const ShaderParameter& param)
{
    shaderParams.push_back(param);
}
