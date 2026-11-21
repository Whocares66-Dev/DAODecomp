#include <intrin.h>
namespace std {
class wstring {
public:
    int pad[7];
    wstring(const wchar_t* s);
    ~wstring();
};
}

class Stub {
public:
    void* GetAddress_0x4();
    void* GetDword_0x0();
};

namespace Graphics {
class MaterialObject {
public:
    bool HasTextureParameter(void* name);
};

class MaterialObjectInstance {
public:
    void SetTextureParameter(const void* name, const void* resourceName);
};
}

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
namespace PtrVector_AtOrDefault { extern Graphics::IRenderableNode* s_default; }
extern "C" void __cdecl _invalid_parameter_noinfo(void);
namespace ECBase {
template<class T> struct ECDynArray {
 int unk0; T* first; T* last; T* end;
 __forceinline unsigned size() const { return first == 0 ? 0 : (unsigned)(((int)last-(int)first)>>2); }
 __forceinline T& operator[](unsigned pos) { if (!(pos < size())) _invalid_parameter_noinfo(); return *(first+pos); }
 __forceinline T* AtOrDefault(unsigned index) { if (index < size()) return &(*this)[index]; return (T*)&PtrVector_AtOrDefault::s_default; }
};
}
namespace GraphicsStructures {
class Object {
public:
    void ApplyRemoteMaterial(void* param);
private:
    int pad0[0x60 / 4];
    ECBase::ECDynArray<Graphics::IRenderableNode*> renderableNodes;
    int pad1[(0x2f8 - 0x70) / 4];
    void* appliedRemoteMaterial;
    bool hasAppliedRemoteMaterial;
};
}

namespace PtrVector_AtOrDefault {
extern Graphics::IRenderableNode* s_default;
}

// FUNCTION: 0x00546350
void GraphicsStructures::Object::ApplyRemoteMaterial(void* param)
{
    unsigned int i;
    if (param != 0) {
        unsigned int count = renderableNodes.size();
        _ReadWriteBarrier();
        i=0;
        if (count > i) {
            do {
                Graphics::IRenderableNode** p = renderableNodes.AtOrDefault(i);
                Graphics::MaterialObjectInstance* mi = (*p)->GetMaterialInstance();
                if (mi != 0) {
                    bool has;
                    {
                        std::wstring name(L"mml_tRMPDecal");
                        has = ((Graphics::MaterialObject*)((Stub*)((Stub*)mi)->GetAddress_0x4())->GetDword_0x0())->HasTextureParameter(&name);
                    }
                    if (has) {
                        {
                            std::wstring name2(L"mml_tRMPDecal");
                            mi->SetTextureParameter(&name2, (char*)param + 0x10);
                        }
                        hasAppliedRemoteMaterial = true;
                        appliedRemoteMaterial = param;
                    }
                }
                ++i;
            } while (i < count);
        }
    }
}
