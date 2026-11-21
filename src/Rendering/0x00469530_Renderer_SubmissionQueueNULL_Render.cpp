extern "C" void __cdecl _invalid_parameter_noinfo();
#include <xmmintrin.h>

namespace Graphics { class RenderObject; }

namespace PtrVector_AtOrDefault {
extern Graphics::RenderObject* s_default;
}

namespace std {
template<class T>
struct vector {
    unsigned size() const { return _First == 0 ? 0u : (unsigned)(_Last - _First); }
    __forceinline T& operator[](unsigned index) {
        if (!(index < size())) _invalid_parameter_noinfo();
        return _First[index];
    }
    __forceinline T& AtOrDefault(unsigned index) {
        if (index < size()) return (*this)[index];
        return PtrVector_AtOrDefault::s_default;
    }
    int unk0;
    T* _First;
    T* _Last;
    T* _End;
    void _Tidy() throw();
    ~vector() { _Tidy(); }
};
}

namespace Graphics {
class MaterialObjectInstance;
class MaterialObjectInstance {
public:
    unsigned long long GetCategories();
    void SetSemanticOverride(void* material, int clearAfterRender);
};
class MaterialSemantic { public: __int64 GetCategories(); };
}

class MaterialObjectRef {
public:
    void* FindMaterialById(int id);
};

namespace SmartData {
class Attribute {
public:
    int Get();
};
}

namespace Renderer {
class EclipseUmbraScene { public: static unsigned __int64 s_nonOpaquePassMask; };
}



namespace Graphics {
class RenderObject {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void* vf08();
    virtual void* vf0C();
    virtual void vf10();
    virtual void vf14(void* drawContext);
    virtual Graphics::MaterialObjectInstance* GetMaterialObjectInstance();
};
}

namespace Renderer {
class SubmissionQueue {
public:
    virtual ~SubmissionQueue();
    virtual void AddAll(void * items);
    virtual void Submit() = 0;
    virtual void Remove() = 0;
    virtual void Render(void * drawContext) = 0;
    virtual void Clear() = 0;
};

class SubmissionQueueNULL : public Renderer::SubmissionQueue {
public:
    int pad0[1];
    int f8;
    int fC;
    int f10;
    int f14;
    int f18;
    int f1C;
    std::vector<Graphics::RenderObject*> items;
    virtual ~SubmissionQueueNULL();
    virtual void AddAll(void * items);
    virtual void Submit();
    virtual void Remove();
    virtual void Render(void * drawContext);
    virtual void Clear();
};
}

static __forceinline void CopyBlock64(char* d, const char* s)
{
    *(__m128*)(d + 0x00) = *(const __m128*)(s + 0x00);
    *(__m128*)(d + 0x10) = *(const __m128*)(s + 0x10);
    *(__m128*)(d + 0x20) = *(const __m128*)(s + 0x20);
    *(__m128*)(d + 0x30) = *(const __m128*)(s + 0x30);
}

// FUNCTION: 0x00469530
void Renderer::SubmissionQueueNULL::Render(void* drawContext)
{
    for (unsigned int i = 0;
         i < items.size();
         ) {
        Graphics::RenderObject* item = items.AtOrDefault(i);
        Graphics::MaterialObjectInstance* obj = item->GetMaterialObjectInstance();
        if (obj != 0) {
            *(Graphics::RenderObject**)((char*)drawContext + 0xe8) = item;
            CopyBlock64((char*)drawContext + 0x40, (const char*)item->vf0C());
            CopyBlock64((char*)drawContext + 0x80, (const char*)item->vf08());

            if (f8 != -1) {
                void* material;
                union { unsigned __int64 value; struct { unsigned lo, hi; }; } cats;
                cats.value = obj->GetCategories();
                cats.lo &= f18;
                cats.hi &= f1C;
                if (cats.value != 0) {
                    material = ((MaterialObjectRef*)obj)->FindMaterialById(f10);
                } else {
                    material = 0;
                    Graphics::MaterialSemantic* semantic = (Graphics::MaterialSemantic*)((SmartData::Attribute*)obj)->Get();
                    if (semantic != 0) {
                        unsigned __int64 mask = EclipseUmbraScene::s_nonOpaquePassMask;
                        if ((semantic->GetCategories() & mask) == 0)
                            material = ((MaterialObjectRef*)obj)->FindMaterialById(fC);
                    }
                    if (material == 0)
                        material = ((MaterialObjectRef*)obj)->FindMaterialById(f8);
                }
                if (material == 0) goto next;
                obj->SetSemanticOverride(material, 1);
            }
            item->vf14(drawContext);
        }
    next:
        ++i;
    }
}
