namespace std {
struct vector {
    unsigned int* first;
    unsigned int* last;
    unsigned int* end;
    unsigned int* reserved;
    void** back();
    bool empty() const;
    void _Tidy() throw();
    ~vector() { _Tidy(); }
};
}

namespace Renderer {
class ObjectNodeLightReference;
}

namespace General {
template <class T>
class SafePointer {
public:
    SafePointer& operator=(void* light);
};

template <class T>
class SafePointerList {
public:
    SafePointerList() : list(0) { pad14 = 0; }
    virtual ~SafePointerList();
    std::vector list;
    int pad14;
};
}

// FUNCTION: 0x00463010
General::SafePointerList<Renderer::ObjectNodeLightReference>::~SafePointerList()
{
    while (!list.empty()) {
        list.back();
        ((General::SafePointer<Renderer::ObjectNodeLightReference>*)*list.back())->operator=(0);
        list.back();
    }
}
