namespace std {
template<class T> struct vector {
    void* allocator;
    T* first;
    T* last;
    T* end;

    static T s_default;

    __forceinline unsigned size() const {
        return first ? static_cast<unsigned>(last - first) : 0;
    }
};
}

namespace Renderer {
class FrameBufferEffect {
public:
    void DetachFromRequirements();
    void RemoveDependent(FrameBufferEffect* dependent);
private:
    char pad0[0x70];
    std::vector<FrameBufferEffect*> requirements;
};
}

// FUNCTION: 0x0045F680
void Renderer::FrameBufferEffect::DetachFromRequirements() {
    FrameBufferEffect** first = requirements.first;
    unsigned count;
    if (first == 0)
        count = 0;
    else
        count = static_cast<unsigned>(requirements.last - first);

    for (unsigned i = 0; i < count; ) {
        unsigned bound = requirements.size();
        first = requirements.first;
        FrameBufferEffect** slot = first;
        if (i < bound)
            slot += i;
        else
            slot = &std::vector<FrameBufferEffect*>::s_default;
        (*slot)->RemoveDependent(this);
        if (i + 1 < count) {
            ++i;
            continue;
        }
        break;
    }
}
