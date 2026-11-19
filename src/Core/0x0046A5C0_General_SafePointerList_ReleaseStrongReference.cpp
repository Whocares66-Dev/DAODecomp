namespace std {
struct vector {
    unsigned int* first;
    unsigned int* last;
    unsigned int* end;
    unsigned int* reserved;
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
};
}

// FUNCTION: 0x0046A5C0
int General::SafePointerList<Renderer::ObjectNodeLightReference>::ReleaseStrongReference()
{
    int count = --pad14;
    if (count == 0) {
        delete this;
        return 0;
    }
    return count;
}
