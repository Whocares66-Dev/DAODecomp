namespace std {
struct wstring {
    int pad[7];
    ~wstring();
};
template<class T> struct vector {
    int pad[4];
    void _Tidy() throw();
    ~vector() { _Tidy(); }
};
}

namespace ECBase {
template<class T> struct ECDynArray {
    int pad[4];
    void DeleteAll(bool deleteElements);
};
}

namespace Graphics {
class MaterialObjectInstance {
public:
    virtual ~MaterialObjectInstance();
};
}

namespace Renderer {
class FrameBufferFilter {
public:
    virtual ~FrameBufferFilter();
private:
    bool enabled4;
    bool enabled5;
    char pad6[2];
    std::wstring name;                       // +0x08
    std::vector<void*> items;                // +0x24
    Graphics::MaterialObjectInstance* material34; // +0x34
};
}

// FUNCTION: 0x004604E0
Renderer::FrameBufferFilter::~FrameBufferFilter()
{
    ((ECBase::ECDynArray<void*>*)&items)->DeleteAll(true);
    if (enabled5) {
        delete material34;
        material34 = 0;
    }
}
