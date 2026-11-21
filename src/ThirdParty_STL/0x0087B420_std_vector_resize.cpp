// best attempt, score 4 (0 = match), GPT-6 Luna (Codex): Score 4, 0 bytes differ; sole reference issue is constructor name: address library identifies 0x00872D50 as D3DDriver::ShaderParameter::D3DDriver::ShaderParameter, while C++ declares the default constructor as ShaderParameter::ShaderParameter. Tried a nested D3DDriver type, but a second constructor cannot truthfully be called for this element; NAME: 0x00872D50 D3DDriver::ShaderParameter::D3DDriver::ShaderParameter cannot be right because the class element type is D3DDriver::ShaderParameter and its constructor in C++ must be ShaderParameter::ShaderParameter.
namespace D3DDriver {
struct ShaderParameter {
    struct D3DDriver {
        D3DDriver();
    };
    ShaderParameter();
    ShaderParameter(const ShaderParameter& other);
    ~ShaderParameter();
    int pad[19];
};
}

namespace std {
template <class T>
struct vector {
    void resize(unsigned int n, T v);
};
}

namespace D3DDriver {
class ShaderParameterVector : public std::vector<ShaderParameter> {
public:
    void resize(unsigned int n);
};

// FUNCTION: 0x0087B420
void ShaderParameterVector::resize(unsigned int n) {
    std::vector<ShaderParameter>::resize(n, ShaderParameter());
}
}
