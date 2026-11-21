#pragma once

namespace Renderer { class FrameBufferFilter; }
namespace std {
template <class T> struct vector {
    int pad0;
    Renderer::FrameBufferFilter** first;
    Renderer::FrameBufferFilter** last;
    int pad3;
    static T s_default;
    vector(unsigned int n = 0);
    void _Tidy() throw();
    ~vector() throw() { _Tidy(); }
    void push_back(const T& v);
    unsigned int size() const {
        if (first == 0) return 0;
        return (unsigned int)(last - first);
    }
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
    virtual ~FrameBufferStage();
    FrameBufferStage(const std::wstring& name, int event);
    void Refresh();
    void AddFilter(unsigned int filter);
    std::wstring name;
    int event;
    bool filtersDirty;
    std::vector<unsigned int> filterIds;
};
}
