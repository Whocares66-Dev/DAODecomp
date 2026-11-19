namespace std {
struct vector {
    unsigned int* first;
    unsigned int* last;
    unsigned int* end;
    unsigned int* reserved;
    void push_back(const unsigned int& v);
};
}

namespace Core {
class Core {
public:
    void GetVectorRange(void* outBegin, void* outEnd);
};
}

namespace ECBase {
template <class T>
class ECDynArray {
public:
    void RemoveAt(unsigned int index);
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
    void RemoveReference(void* ref, unsigned char weak);
};
}

// FUNCTION: 0x004628A0
void General::SafePointerList<Renderer::ObjectNodeLightReference>::RemoveReference(void* ref, unsigned char weak)
{
    unsigned int* begin;
    unsigned int* end;
    ((Core::Core*)&list)->GetVectorRange(&begin, &end);
    unsigned int* it = begin;
    if (begin < end) {
        do {
            if (*it == (unsigned int)ref) {
                ((ECBase::ECDynArray<unsigned int>*)&list)->RemoveAt((unsigned int)(it - begin));
                break;
            }
            ++it;
        } while (it < end);
    }
    if (pad14 != 0) {
        if (weak == 0) {
            pad14 = pad14 - 1;
        }
        if (pad14 == 0) {
            delete this;
        }
    }
}
