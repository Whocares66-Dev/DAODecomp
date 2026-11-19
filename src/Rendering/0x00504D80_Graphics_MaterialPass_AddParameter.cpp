namespace std {
template<class T>
struct vector {
    void push_back(const T& v);
};
}

namespace Graphics {
class MaterialPass {
public:
    int pad0[0x68 / 4];
    std::vector<unsigned int> parameters;
    void AddParameter(unsigned int parameter);
};
}

// FUNCTION: 0x00504D80
void Graphics::MaterialPass::AddParameter(unsigned int parameter)
{
    if (parameter != 0) {
        parameters.push_back(parameter);
    }
}
