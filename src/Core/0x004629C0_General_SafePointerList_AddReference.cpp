namespace std {
struct vector {
    unsigned int* first;
    unsigned int* last;
    unsigned int* end;
    unsigned int* reserved;
    void push_back(const unsigned int& v);
};
}

namespace Renderer {
class ObjectNodeLightReference;
}

namespace General {
template <class T>
class SafePointerList {
public:
    SafePointerList() : list(0) { pad14 = 0; }
    virtual ~SafePointerList();
    std::vector list;
    int pad14;
    int ReleaseStrongReference();
    void AddReference(void* ref, unsigned char weak);
};
}

// FUNCTION: 0x004629C0
void General::SafePointerList<Renderer::ObjectNodeLightReference>::AddReference(void* ref, unsigned char weak)
{
    const unsigned int& r = (unsigned int&)ref;
    list.push_back(r);
    if (weak == 0) {
        pad14++;
    }
}
