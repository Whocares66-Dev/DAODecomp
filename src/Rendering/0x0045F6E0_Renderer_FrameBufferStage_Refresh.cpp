namespace Renderer {
class FrameBufferFilter {
public:
    void Refresh();
};
}

namespace std {
template<class T> struct vector {
    static T s_default;
};
}

namespace Renderer {

struct FilterVector {
    int pad0;
    FrameBufferFilter** first;
    FrameBufferFilter** last;

    unsigned int size() const {
        if (first == 0) {
            return 0;
        }
        return (unsigned int)(last - first);
    }
};

class FrameBufferStage {
public:
    void Refresh();
private:
    int pad0[10];
    FilterVector filters;
};

}

// FUNCTION: 0x0045F6E0
void Renderer::FrameBufferStage::Refresh() {
    for (unsigned int i = 0; i < filters.size(); ++i) {
        FrameBufferFilter** p = (i < filters.size()) ? &filters.first[i] : &std::vector<FrameBufferFilter*>::s_default;
        (*p)->Refresh();
    }
}
