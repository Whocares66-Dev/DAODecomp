namespace std {
template<class T> struct vector {
    void push_back(const T& v);
};
}

namespace Renderer {
class FrameBufferEffect {
public:
    void* FindStage(void* name);
};
}

namespace Graphics {

class MaterialEffectPass {
public:
    bool AddStage(void* name);
private:
    int pad0[69];                                  // 0x00..0x113
    Renderer::FrameBufferEffect* effect;           // 0x114
    std::vector<unsigned int> stages;              // 0x118
};

}

// FUNCTION: 0x00504EB0
bool Graphics::MaterialEffectPass::AddStage(void* name)
{
    if (effect != 0) {
        name = effect->FindStage(name);
        if (name != 0) {
            stages.push_back(reinterpret_cast<const unsigned int&>(name));
            return true;
        }
    }
    return false;
}
