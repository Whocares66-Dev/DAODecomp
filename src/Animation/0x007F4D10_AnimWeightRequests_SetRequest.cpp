extern "C" void __cdecl _invalid_parameter_noinfo();
namespace std {
template<class T>
struct vector {
    int unk0;
    T* _Myfirst;
    T* _Mylast;
    T* _Myend;
    void resize(unsigned int n);
    unsigned int size() const { return _Myfirst == 0 ? 0 : (unsigned int)(_Mylast - _Myfirst); }
    __forceinline T& operator[](unsigned i) { if (!(i < size())) _invalid_parameter_noinfo(); return _Myfirst[i]; }
    ~vector() {}
};
}

class AnimBase;

class AnimWeightRequests {
public:
    struct Request {
        float weight;
        int kind;
    };
    AnimBase* owner;
    unsigned int animId;
    std::vector<Request> requests;
    bool started;
    static Request s_defaultRequest;
    void Apply(float blendTime);
    __forceinline Request& Get(std::vector<Request>* v, unsigned int slot) { if (slot < v->size()) return (*v)[slot]; return s_defaultRequest; }
    void SetRequest(unsigned int slot, int mode, float weight, float blendTime);
};

// FUNCTION: 0x007F4D10
void AnimWeightRequests::SetRequest(unsigned int slot, int mode, float weight, float blendTime)
{
    std::vector<Request>* v = &requests;
    if (!(slot < v->size()))
        v->resize(slot + 1);
    Get(v, slot).weight = weight;
    Get(v, slot).kind = mode;
    Apply(blendTime);
}
