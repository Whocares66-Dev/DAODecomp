// Candidate for 0x00460400 Renderer::FrameBufferStage::AddFilter.

namespace std {
template <class T>
struct vector {
    void push_back(const T& v);
};
}

namespace Renderer {
class FrameBufferStage {
public:
    void AddFilter(unsigned int filter);
    int pad0[9];
    bool filtersDirty;
    bool pad1[3];
    std::vector<unsigned int> filterIds;
};
}

// FUNCTION: 0x00460400
void Renderer::FrameBufferStage::AddFilter(unsigned int filter)
{
    if (filter != 0 && *((char*)filter + 4) != 0) {
        filterIds.push_back(filter);
        filtersDirty = true;
    }
}
