namespace std {
class wstring {
public:
    int pad[7];
    wstring();
    wstring(const wchar_t* s);
    ~wstring();
};

template<class K, class V>
class map {
public:
    int pad[11];
    ~map();
};

template<class T>
class vector {
public:
    int pad[4];
    vector(unsigned int n);
    void _Tidy();
    ~vector() { _Tidy(); }
};
}

namespace ECBase {
class ECString {
public:
    void Assign(const void* s);
};
}

class NamedWStringMap {
public:
    int pad[11];
    NamedWStringMap(void* param_1);
    ~NamedWStringMap();
};

namespace Renderer {
class FrameBufferEffect {
public:
    FrameBufferEffect(const void* name);
    virtual ~FrameBufferEffect();
    virtual void Run();
    void UpdateDependencies(unsigned int flags);
    void DeleteResources();
private:
    unsigned char enabled;
    std::wstring name;
    std::vector<void*> stages;
    NamedWStringMap resources;
    std::vector<void*> dependents;
    std::vector<void*> requirements;
    unsigned int layer;
    int minLod;
    unsigned char availability;
};
}

// FUNCTION: 0x00461400
Renderer::FrameBufferEffect::FrameBufferEffect(const void* name)
    : enabled(0), stages(0), resources(0), dependents(0), requirements(0) {
    layer = 0;
    minLod = 0;
    availability = 0;
    ((ECBase::ECString*)&this->name)->Assign(name);
}
