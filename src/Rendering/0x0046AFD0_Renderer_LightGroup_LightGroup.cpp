namespace std {
template<class T>
struct vector {
    vector(unsigned int n);
};
}

namespace Renderer {
class LightGroup {
public:
    LightGroup();
    std::vector<unsigned int> indices;
};
}

// FUNCTION: 0x0046AFD0
Renderer::LightGroup::LightGroup() : indices(0)
{
}
