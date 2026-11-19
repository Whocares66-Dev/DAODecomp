namespace std {
template<class A, class B> struct pair { A first; B second; };
template<class T> struct vector {
    int unk0[4];
    vector(int n = 0);
    void _Tidy() throw();
    ~vector() throw();
};
}

namespace Graphics {
class MaterialPassStateArray {
public:
    int unk0[2];
    MaterialPassStateArray(int n = 0);
    void Clear();
};

class MaterialStateOverride {
public:
    int mode;
    std::vector<std::pair<int,int> > states;
    void* builtForTechnique;
    void* instance;
    unsigned char dirty;
    unsigned char pad1, pad2, pad3;
    MaterialPassStateArray passBindings;
    float* opacityValue;
    MaterialStateOverride();
};
}

// FUNCTION: 0x004F4D20
Graphics::MaterialStateOverride::MaterialStateOverride()
    : mode(6), states(0), builtForTechnique(0), instance(0), dirty(0), pad1(0), passBindings(0)
{
    opacityValue = 0;
}
