namespace std {
template<class T>
struct vector {
    void push_back(const T& v);
};
}

namespace Renderer {

class FrameBufferEffects {
public:
    std::vector<void*> effects;
    unsigned char enabled;

    void Sort();
    void Add(void* effect, unsigned char sort);
};

// FUNCTION: 0x00457400
void FrameBufferEffects::Add(void* effect, unsigned char sort)
{
    if (effect != 0) {
        effects.push_back(effect);
        if (sort != 0) {
            Sort();
        }
    }
}

}
