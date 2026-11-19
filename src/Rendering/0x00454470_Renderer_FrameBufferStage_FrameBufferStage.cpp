namespace std {
template <class T>
struct vector {
    int pad[4];
    vector(unsigned int n = 0);
    void _Tidy() throw();
    ~vector() throw() { _Tidy(); }
};
struct wstring {
    int pad[7];
    wstring();
    ~wstring();
    wstring& operator=(const wstring& other);
};
}

namespace Renderer {
class FrameBufferStage {
public:
    FrameBufferStage(const std::wstring& name, int event);
    virtual ~FrameBufferStage();
    std::wstring name;
    int event;
    bool filtersDirty;
    std::vector<unsigned int> filterIds;
};
}

// FUNCTION: 0x00454470
Renderer::FrameBufferStage::FrameBufferStage(const std::wstring& n, int e)
    : event(e), filtersDirty(false)
{
    name = n;
}
