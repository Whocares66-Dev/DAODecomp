namespace std {
template<class T> struct vector {
    static T s_default;
};
}

namespace Renderer {

class FrameBufferStage {
public:
    void Refresh();
};

struct StageVector {
    FrameBufferStage** first;
    FrameBufferStage** last;

    unsigned int size() const {
        if (first == 0) {
            return 0;
        }
        return (unsigned int)(last - first);
    }
};

class FrameBufferEffect {
public:
    void Refresh();
private:
    int pad0[10];
    StageVector stages;
};

}

// FUNCTION: 0x0045F820
void Renderer::FrameBufferEffect::Refresh() {
    for (unsigned int i = 0; i < stages.size(); ++i) {
        FrameBufferStage** p = (i < stages.size()) ? &stages.first[i] : &std::vector<FrameBufferStage*>::s_default;
        (*p)->Refresh();
    }
}
