// The stand-in push_back has a body (not inlined) so the compiler can see it does not keep the
// reference: then `pass` stays in edi across the calls while its stack slot is what is pushed.
// The game got the same effect from link-time code generation, which sees the real push_back.
namespace std {
template<class T>
struct vector {
    int alval;
    T* first;
    T* last;
    T* end;
    __declspec(noinline) void push_back(const T& v) { if (last != end) *last++ = v; }
};
}

namespace Graphics {
class VertexStreamMask {
public:
    int unk0;
    int unk4;
    int unk8;
    void Merge(const VertexStreamMask& other);
};

class IMemoryFootprint {
public:
    virtual ~IMemoryFootprint();
    virtual void GetMemoryFootprint(int* a, int* b) = 0;
};
class MaterialPass : public IMemoryFootprint {
public:
    virtual void Load();
    virtual void Apply();
    virtual bool Validate();
    virtual void Rebind();
    virtual void ApplyParameter();
    virtual bool vf1C();
    VertexStreamMask* GetVertexStreamMask();
};
class MaterialTechnique : public IMemoryFootprint {
public:
    int pad4[7];
    unsigned char unk20;
    unsigned char unk21;
    unsigned char unk22;
    unsigned char unk23;
    VertexStreamMask pr;
    std::vector<unsigned int> vec;
    void AddPass(MaterialPass* pass);
};
}

// FUNCTION: 0x00507200
void Graphics::MaterialTechnique::AddPass(MaterialPass* pass)
{
    if (pass) {
        if (!pass->vf1C()) {
            unk22 = 0;
        }
        pr.Merge(*pass->GetVertexStreamMask());
        vec.push_back(reinterpret_cast<unsigned int&>(pass));
    }
}
