#pragma once

namespace std {
template<class T>
struct vector {
    vector(unsigned int n);
    T* first;
    T* last;
    T* end;
    T* reserved;
    void push_back(const T& v);
    void** back();
    bool empty() const;
    void _Tidy() throw();
    ~vector() { _Tidy(); }
};
}

namespace Core {
class Core {
public:
    void GetVectorRange(void* outBegin, void* outEnd);
};
}

namespace ECBase {
template<class T>
class ECDynArray {
public:
    void RemoveAt(unsigned int index);
};
}

namespace Renderer {
class ObjectNodeLightReference;
}

namespace General {
template<class T>
class SafePointer {
public:
    SafePointer& operator=(void* light);
};

template<class T>
class SafePointerList {
public:
    SafePointerList() : list(0) { pad14 = 0; }
    virtual ~SafePointerList();
    int ReleaseStrongReference();
    void AddReference(void* ref, unsigned char weak);
    void RemoveReference(void* ref, unsigned char weak);

    std::vector<unsigned int> list; // +0x04, 16 bytes
    int pad14;                     // +0x14, strong reference count
};
}
