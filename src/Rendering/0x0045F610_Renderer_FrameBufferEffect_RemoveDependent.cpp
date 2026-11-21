extern "C" void __cdecl _invalid_parameter_noinfo(void);
namespace Renderer {
class FrameBufferEffect;
}

namespace ECBase {
template <class T>
class ECDynArray {
public:
    void RemoveAt(unsigned int index);
    __forceinline Renderer::FrameBufferEffect*& at(unsigned int i);
    __forceinline unsigned int size() { if (first == 0) return 0; return (unsigned int)(last-first); }
    __forceinline Renderer::FrameBufferEffect*& operator[](unsigned int i) { if (!(i < size())) _invalid_parameter_noinfo(); return first[i]; }
    int unk0;
    Renderer::FrameBufferEffect** first;
    Renderer::FrameBufferEffect** last;
};
}

namespace std {
template <class T>
class vector {
public:
    static void* s_default;
};
}

template<class T>
__forceinline Renderer::FrameBufferEffect*& ECBase::ECDynArray<T>::at(unsigned int i) {
    if (i < size()) return (*this)[i];
    return *(Renderer::FrameBufferEffect**)&std::vector<Renderer::FrameBufferEffect*>::s_default;
}

namespace Renderer {

class FrameBufferEffect {
public:
    void RemoveDependent(FrameBufferEffect* effect);
private:
    int pad0[24];
    ECBase::ECDynArray<unsigned int> dependents;
};

}

// FUNCTION: 0x0045F610
void Renderer::FrameBufferEffect::RemoveDependent(FrameBufferEffect* effect)
{
    ECBase::ECDynArray<unsigned int>* d = &dependents;
    unsigned int index = 0;
    unsigned int count = d->size();
    bool removed = false;
    do {
        if ((unsigned int)index >= (unsigned int)count) {
            return;
        }
        if (d->at(index) == effect) {
            removed = true;
            d->RemoveAt(index);
        }
        index = index + 1;
    } while (!removed);
}
