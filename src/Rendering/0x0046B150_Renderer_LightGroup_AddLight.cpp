// Candidate for 0x0046B150 Renderer::LightGroup::AddLight.

namespace std {
template<class T>
struct vector {
    int _Alval;
    T* _Myfirst;
    T* _Mylast;
    T* _Myend;
    void push_back(const T& v);
};
}

namespace Renderer {
class LightSlot {
public:
    int pad0[5];
    LightSlot(void* ref, bool flag, bool fadingIn);
};

class LightGroup {
public:
    void AddLight(void* choice, bool chosen, bool fade);
    std::vector<void*> indices;
};
}

// FUNCTION: 0x0046B150
void Renderer::LightGroup::AddLight(void* choice, bool chosen, bool fade)
{
    *(void**)&fade = new LightSlot(choice, chosen, fade);
    indices.push_back(*(void**)&fade);
}
