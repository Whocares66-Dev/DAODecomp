namespace std {
class wstring {
public:
    wstring(const wchar_t* s);
    ~wstring();
private:
    int pad[7];
};
}

class Stub;

namespace Graphics {
class MaterialObject {
public:
    bool HasTextureParameter(const std::wstring& name);
};

class MaterialObjectInstance {
public:
    void RemoveTextureParameter(std::wstring* name);
    Stub* GetAddress_0x4();
};
}

class Stub {
public:
    Graphics::MaterialObject* GetDword_0x0();
};

namespace Graphics {
class IRenderableNode {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual Graphics::MaterialObjectInstance* GetMaterialInstance();
};

}
using Graphics::IRenderableNode;

namespace PtrVector_AtOrDefault {
extern IRenderableNode* s_default;
}

extern "C" void __cdecl _invalid_parameter_noinfo();
struct NodeVec {
    IRenderableNode** first;
    IRenderableNode** last;
    __forceinline unsigned size() const { return first == 0 ? 0 : (unsigned)(((int)last-(int)first)>>2); }
    __forceinline IRenderableNode*& operator[](unsigned pos) {
        if (!(pos < size())) _invalid_parameter_noinfo();
        return *(first+pos);
    }
    __forceinline IRenderableNode** AtOrDefault(unsigned index) {
        if (index < size()) return &(*this)[index];
        return &PtrVector_AtOrDefault::s_default;
    }
};
namespace GraphicsStructures {
class Object {
public:
    void RemoveRemoteMaterial(void* material);
private:
    int pad0[0x5c / 4];
    NodeVec nodes;
    int pad1[(0x2f0 - 0x64) / 4];
    void* appliedRemoteMaterial;
    bool hasAppliedRemoteMaterial;
};
}

// FUNCTION: 0x00546490
void GraphicsStructures::Object::RemoveRemoteMaterial(void* material)
{
    char* other;
    if (material != 0 && (other = (char*)material - 8) != 0 && appliedRemoteMaterial != 0 &&
        *(void**)(other + 0x2f4) == appliedRemoteMaterial)
    {
        unsigned count = nodes.size();
        for (unsigned i = 0; i < count; ++i) {
            IRenderableNode** p = nodes.AtOrDefault(i);
            Graphics::MaterialObjectInstance* inst = (*p)->GetMaterialInstance();
            if (inst != 0) {
                bool has;
                {
                    std::wstring name(L"mml_tRMPDecal");
                    has = inst->GetAddress_0x4()->GetDword_0x0()->HasTextureParameter(name);
                }
                if (has) {
                    std::wstring name2(L"mml_tRMPDecal");
                    inst->RemoveTextureParameter(&name2);
                }
            }
        }
        appliedRemoteMaterial = 0;
        hasAppliedRemoteMaterial = false;
    }
}
