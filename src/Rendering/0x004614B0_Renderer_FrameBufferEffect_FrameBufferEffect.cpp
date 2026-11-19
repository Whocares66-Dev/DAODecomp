namespace std {
class wstring {
public:
    int pad[7];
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
    void _Tidy() throw();
    ~vector() { _Tidy(); }
};
}

namespace ECBase {
template<class T>
class ECDynArray {
public:
    void DeleteAll(bool deleteElements);
};
}

namespace Renderer {
class FrameBufferEffect {
public:
    virtual ~FrameBufferEffect();
    virtual void Run();
    void UpdateDependencies(unsigned int flags);
    void DeleteResources();
private:
    unsigned char enabled;
    std::wstring name;
    std::vector<void*> stages;
    std::map<std::wstring, void*> resources;
    std::vector<void*> dependents;
    std::vector<void*> requirements;
};
}

// FUNCTION: 0x004614B0
Renderer::FrameBufferEffect::~FrameBufferEffect() {
    UpdateDependencies(6);
    ((ECBase::ECDynArray<void*>*)&stages)->DeleteAll(true);
    ((FrameBufferEffect*)&resources)->DeleteResources();
}
