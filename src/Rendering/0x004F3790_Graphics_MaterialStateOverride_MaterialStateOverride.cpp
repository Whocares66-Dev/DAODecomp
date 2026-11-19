namespace std {
template<class T> struct vector {
    int unk0[4];
    void _Tidy() throw();
    ~vector() throw();
};
}

namespace Graphics {
class MaterialPassStateArray {
public:
    int unk0[2];
    void Clear();
};

class MaterialStateOverride {
public:
    int mode;
    std::vector<void*> states;
    void* builtForTechnique;
    void* instance;
    unsigned char dirty;
    unsigned char pad1, pad2, pad3;
    MaterialPassStateArray passBindings;
    float* opacityValue;
    ~MaterialStateOverride();
};
}

// FUNCTION: 0x004F3790
Graphics::MaterialStateOverride::~MaterialStateOverride()
{
    passBindings.Clear();
}
