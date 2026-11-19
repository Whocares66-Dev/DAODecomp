// Candidate for 0x00460390 Renderer::FrameBufferStage::~FrameBufferStage.

namespace std {
template <class T>
struct vector {
    int pad[4];
    void _Tidy() throw();
    ~vector() throw() { _Tidy(); }
};
struct wstring {
    int pad[8];
    ~wstring();
};
}

namespace ECBase {
template <class T>
struct ECDynArray {
    void DeleteAll(bool deleteElements);
};
}

namespace Renderer {
class FrameBufferStage {
public:
    virtual ~FrameBufferStage();
    std::wstring name;
    int pad1;
    std::vector<void*> items;
};
}

// FUNCTION: 0x00460390
Renderer::FrameBufferStage::~FrameBufferStage()
{
    ((ECBase::ECDynArray<void*>*)&items)->DeleteAll(true);
}
