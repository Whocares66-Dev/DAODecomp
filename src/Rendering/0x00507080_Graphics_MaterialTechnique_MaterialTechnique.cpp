namespace std {
struct wstring {
    int pad[7];
    wstring();
    ~wstring();
};
struct pair_tree_bool {
    int pad[3];
    pair_tree_bool();
    ~pair_tree_bool();
};
struct vector_uint {
    int pad[4];
    vector_uint(unsigned n = 0);
    ~vector_uint();
};
}

namespace Graphics {
class IMemoryFootprint {
public:
    virtual ~IMemoryFootprint();
    virtual void GetMemoryFootprint(int* a, int* b) = 0;
};

class MaterialTechnique : public IMemoryFootprint {
public:
    MaterialTechnique();
    virtual void vf08();
    virtual void vf0C();
    virtual void GetPass();
    virtual ~MaterialTechnique();
    virtual void GetMemoryFootprint(int* a, int* b);
    std::wstring name;
    unsigned char unk20;
    unsigned char unk21;
    unsigned char unk22;
    std::pair_tree_bool pr;
    std::vector_uint vec;
};
}

// FUNCTION: 0x00507080
Graphics::MaterialTechnique::MaterialTechnique()
    : name(), unk20(1), unk21(0), unk22(1), pr(), vec(0)
{
}
