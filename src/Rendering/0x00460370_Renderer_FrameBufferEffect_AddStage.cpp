namespace std {
template<class T> struct vector {
    void push_back(const T& v);
};
}

namespace Renderer {
class FrameBufferStage;

class FrameBufferEffect {
public:
    void AddStage(unsigned int stage);
private:
    int pad0[9];
    std::vector<unsigned int> stages;
};
}

// FUNCTION: 0x00460370
void Renderer::FrameBufferEffect::AddStage(unsigned int stage) {
    if (stage != 0) {
        stages.push_back(stage);
    }
}
