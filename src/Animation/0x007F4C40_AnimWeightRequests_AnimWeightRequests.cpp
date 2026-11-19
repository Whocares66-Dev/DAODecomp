// Candidate for 0x007F4C40 AnimWeightRequests::~AnimWeightRequests. Check: python tools/daocheck.py <this file>

namespace std {
template<class T>
struct vector {
    void _Tidy() throw();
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
    ~AnimWeightRequests();
};

// FUNCTION: 0x007F4C40
AnimWeightRequests::~AnimWeightRequests()
{
}
