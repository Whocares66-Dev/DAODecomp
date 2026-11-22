#include <intrin.h>
#pragma intrinsic(_ReadWriteBarrier)
extern "C" __declspec(noreturn) void __cdecl _invalid_parameter_noinfo();
// The verified header lacks wstring(const wchar_t*); this local copy adds it
// and uses equal-sized integer storage to avoid an extra /GS array cookie.
#include "../../scratch/0x00553C90/MaterialSemantic.h"
#include "GraphicsStructures/VertexElement.h"
#include <string.h>

namespace SmartData {
class Attribute {
public:
    virtual void Release(int flags);
    Graphics::MaterialSemantic* Get();
};
}

namespace std {
template<class T> class vector {
public:
    vector(const vector<unsigned int>& other);
    void _Tidy();
    ~vector() { _Tidy(); }
    unsigned int size() const { return first == 0 ? 0 : (unsigned int)(last - first); }
    T& operator[](unsigned int i) { if (!(i < size())) _invalid_parameter_noinfo(); T* p = first+i;
        // Keep address calculation separate from the shared stream read.
        _ReadWriteBarrier(); return *p; }
    int unk0;
    T* first;
    T* last;
    T* end;
};
}

namespace Graphics {
class MaterialTechnique {
public:
    virtual void v0() {} virtual void v1() {} virtual void v2() {}
    virtual const std::vector<unsigned int>* GetStreams();
};
class MaterialPass {
public:
    bool HasVertexStream(int usage);
};
class MaterialObjectManager {
public:
    static MaterialObjectManager* Get();
    void* CreateInstance(void* name);
};
}

namespace GraphicsStructures {
class SpriteParticle {};
template<class T> class ObjectNodeEmitterSprite {
public:
    virtual ~ObjectNodeEmitterSprite();
    virtual void v1() {} virtual void v2() {} virtual void v3() {} virtual void v4() {}
    virtual void v5() {} virtual void v6() {} virtual void v7() {} virtual void v8() {}
    virtual void v9() {} virtual void v10() {} virtual void v11() {} virtual void v12() {}
    virtual void v13() {} virtual void v14() {} virtual void v15() {} virtual void v16() {}
    virtual void v17() {} virtual void v18() {} virtual void v19() {} virtual void v20() {}
    virtual void v21() {} virtual void v22() {} virtual void v23() {} virtual void v24() {}
    virtual void v25() {} virtual void v26() {} virtual void v27() {} virtual void v28() {}
    virtual void v29() {} virtual void v30() {} virtual void v31() {} virtual void v32() {}
    virtual void v33() {} virtual void v34() {} virtual void v35() {} virtual void v36() {}
    virtual void v37() {} virtual void v38() {} virtual void v39() {} virtual void v40() {}
    virtual void v41() {}
    virtual bool VfA8(void* decl);
    bool InitializeDrawBatch();
    bool GetVertexDeclaration(VertexElement* decl);
private:
    char pad0[0x150 - 4];
    SmartData::Attribute* unk150;
    char pad1[0x510 - 0x154];
    int unk510;
};
}

// FUNCTION: 0x00553C90
template<> bool GraphicsStructures::ObjectNodeEmitterSprite<GraphicsStructures::SpriteParticle>::InitializeDrawBatch()
{
    VertexElement small[4];
    VertexElement big[7];
    bool bl = false;
    if (unk150 != 0) {
        Graphics::MaterialSemantic* ms = unk150->Get();
        if (ms != 0) {
            Graphics::MaterialTechnique* tech = (Graphics::MaterialTechnique*)ms->GetTechnique();
            if (tech != 0) {
                const std::vector<unsigned int>* p = tech->GetStreams();
                std::vector<unsigned int> streams(*p);
                for (unsigned int i = 0; i < streams.size(); ++i) {
                    bl |= ((Graphics::MaterialPass*)streams[i])->HasVertexStream(6);
                }
            } else {
                if (unk150) { unk150->Release(1);
                unk150 = 0; }
                Graphics::MaterialObjectManager* mgr = Graphics::MaterialObjectManager::Get();
                std::wstring name(L"default_alpha.mao");
                unk150 = (SmartData::Attribute*)mgr->CreateInstance(&name);
            }
        }
    }
    VertexElement* decl;
    int count;
    if (bl) {
        decl = big;
        count = 7;
        unk510 = 1;
    } else {
        decl = small;
        count = 4;
        unk510 = 0;
    }
    memset(decl, 0, count * 0x18);
    bool result = GetVertexDeclaration(decl);
    if (result) result = VfA8(decl) != 0;
    return result;
}



