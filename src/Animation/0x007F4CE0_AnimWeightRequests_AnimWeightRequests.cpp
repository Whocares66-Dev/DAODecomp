namespace std {
template<class T>
struct vector {
    vector(unsigned int n);
    void _Tidy() throw();
    void* _Myfirst;
    void* _Mylast;
    void* _Myend;
    int _Alloc_pad;
    ~vector() { _Tidy(); }
};
}

class AnimBase;

class AnimWeightRequests {
public:
    AnimBase* owner;
    unsigned int animId;
    std::vector<void*> requests;
    bool started;
    AnimWeightRequests(AnimBase* owner, unsigned int animId);
    ~AnimWeightRequests();
};

// FUNCTION: 0x007F4CE0
AnimWeightRequests::AnimWeightRequests(AnimBase* owner, unsigned int animId)
    : owner(owner), animId(animId), requests(0), started(false)
{
}
