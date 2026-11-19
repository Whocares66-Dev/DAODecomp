namespace std {
template <class T>
struct vector {
    void push_back(const T& v);
};
}

class Renderer {
public:
    class FBEffectRequest {
    public:
        int pad0[0x3c / 4];
        FBEffectRequest(void* owner, void* file, void* effect);
    };

    static std::vector<unsigned int>* s_pendingFBEffectRequests;
    static void QueueFBEffectRequest(void* owner, void* file, void* effect);
};

// FUNCTION: 0x00457AA0
void Renderer::QueueFBEffectRequest(void* owner, void* file, void* effect)
{
    Renderer::FBEffectRequest* p = new Renderer::FBEffectRequest(owner, file, effect);
    s_pendingFBEffectRequests->push_back((unsigned int)p);
}
