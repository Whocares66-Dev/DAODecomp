namespace std {
template<class T>
struct vector {
    vector(unsigned int n);
    void _Tidy() throw();
    ~vector() throw();
};
}

namespace Renderer {
class LightGroup {
public:
    LightGroup();
    ~LightGroup();
    void ClearKeepStorage();
    std::vector<void*> indices;
};
}

// FUNCTION: 0x0046AFF0
Renderer::LightGroup::~LightGroup()
{
    ClearKeepStorage();
}
