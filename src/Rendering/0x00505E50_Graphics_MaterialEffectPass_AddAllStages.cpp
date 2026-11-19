namespace std {
template<class T> struct vector {
    void VectorClear(char c);
    void push_back(const T& v);
};
}

namespace Renderer {
class FrameBufferEffect {
public:
    int GetStageCount() const;
    void* GetStage(unsigned int index);
};
}

namespace Graphics {

class MaterialEffectPass {
public:
    bool AddAllStages();
private:
    int pad1[69];                                  // 0x00..0x113
    Renderer::FrameBufferEffect* field_0x114;      // 0x114
    std::vector<unsigned int> stages;              // 0x118
};

}

// FUNCTION: 0x00505E50
bool Graphics::MaterialEffectPass::AddAllStages()
{
    if (field_0x114 != 0) {
        stages.VectorClear('\0');
        unsigned int count = field_0x114->GetStageCount();
        unsigned int index = 0;
        if (count > 0) {
            do {
                void* stage = field_0x114->GetStage(index);
                stages.push_back(reinterpret_cast<const unsigned int&>(stage));
                index = index + 1;
            } while (index < count);
        }
        return true;
    }
    return false;
}
