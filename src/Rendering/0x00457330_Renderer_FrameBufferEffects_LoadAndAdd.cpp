namespace std {
template<class T> class vector {
public:
    vector(unsigned int reserve);
    void push_back(const T& v);
    void _Tidy() throw();
    ~vector() { _Tidy(); }
    __forceinline unsigned int size() const { return first == 0 ? 0 : (unsigned int)(last-first); }
    __forceinline T& operator[](unsigned int i) { return i < size() ? first[i] : s_default; }
    int pad0;
    T* first;
    T* last;
    T* end;
    static T s_default;
};
}

namespace Renderer {

class FrameBufferEffect {
public:
    void SetEnabled(bool enabled);
};

class FrameBufferEffects {
public:
    std::vector<void*> effects;
    void Sort();
    unsigned int LoadAndAdd(void* name, bool enabled);
};

int __cdecl LoadFrameBufferEffects(void* fileName, void* effectsOut);

}

// FUNCTION: 0x00457330
unsigned int Renderer::FrameBufferEffects::LoadAndAdd(void* name, bool enabled)
{
    std::vector<Renderer::FrameBufferEffect*> local(0);
    unsigned int count = LoadFrameBufferEffects(name, &local);
    if (count != 0) {
        bool en = enabled;
        for (unsigned int i = 0; i < count; ++i) {
            name = local[i];
            if (name != 0) {
                ((Renderer::FrameBufferEffect*)name)->SetEnabled(en);
                effects.push_back(name);
            }
        }
        Sort();
    }
    return count;
}
