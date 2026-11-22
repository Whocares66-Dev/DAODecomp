#include <intrin.h>
#pragma intrinsic(_ReadWriteBarrier)
namespace Multithreading {
    template<class T> class SynchSafePointer {
    public:
        T* target;
        unsigned char weak;
        void Release();
        ~SynchSafePointer() { Release(); }
    };
}

extern "C" void __cdecl _invalid_parameter_noinfo();
namespace Graphics {
    class MaterialParameterBlock;
    class MaterialPass {
    public:
        virtual ~MaterialPass();
        virtual void GetMemoryFootprint(int*,int*);
        virtual bool Load();
        virtual bool Apply(void* p1, void* p2, void* p3, MaterialParameterBlock* value, int flag);
    };

    class MaterialTechnique {
    public:
        virtual void vf00();
        virtual void vf04();
        virtual void vf08();
        virtual void* GetPasses();
    };

    class MaterialSemantic {
    public:
        MaterialTechnique* GetTechnique();
    };

    struct MaterialStateOverride {
        char pad0[0x1c];
        unsigned char dirty;
        unsigned char field1d;
        char pad1[10];
        float* opacityValue;
        void Apply();
    };

    class MaterialObjectManager {
    public:
        static MaterialObjectManager* Get();
        Multithreading::SynchSafePointer<int> GetObject(void* name);
    };
}

namespace std {
    struct wstring { int pad[7]; };
    template<class T> struct vector {
        int unk0;
        T* first;
        T* last;
        T* end;
        T* begin();
        static T s_default;
        __forceinline unsigned size() const { return first == 0 ? 0 : (unsigned)(last-first); }
        __forceinline T& operator[](unsigned i) { if (!(i < size())) _invalid_parameter_noinfo(); return *(first + i); }
        __forceinline T& AtOrDefault(unsigned i) { if (i < size()) return (*this)[i]; return s_default; }
    };
}

namespace Graphics {
    class MaterialObjectInstance {
    public:
        virtual ~MaterialObjectInstance();
        virtual void GetMemoryFootprint(int*,int*);
        virtual bool Render(void* p1, void* p2, void* p3);
        void SetSemanticOverride(void* mat, int clear);
        void SetInstanceOverride(void* inst, int clear);
        void ApplyPassParameters(MaterialPass* pass, unsigned int index);
        void PreparePassBlock(MaterialPass* pass, unsigned int index);
        void SetMaterialObject(void* objectHandle);

        static std::wstring s_fallbackMaterialObjectName;

        char pad4[8];
        MaterialSemantic* semantic;
        unsigned char unk10;
        char pad11[0x2c - 0x11];
        std::vector<MaterialParameterBlock*> passes;
        MaterialSemantic* sem3c;
        int unk40;
        MaterialObjectInstance* inst44;
        int unk48;
        char pad4c[0xb4 - 0x4c];
        MaterialStateOverride stateOverride;
    };
}

// FUNCTION: 0x004F5840
bool Graphics::MaterialObjectInstance::Render(void* p1, void* p2, void* p3)
{
    unsigned int index = 0;
    if (this->inst44 != 0) {
        bool r = this->inst44->Render(p1, p2, p3);
        if (this->unk48 == 1)
            this->SetInstanceOverride(0, 0);
        return r;
    }
    MaterialSemantic* overrideSemantic = this->sem3c;
    bool b8 = overrideSemantic != 0;
    MaterialSemantic* sem;
    int local18 = 0;
    if (!b8) {
        if (this->stateOverride.dirty != 0)
            this->stateOverride.Apply();
        sem = this->semantic;
        if (this->stateOverride.field1d != 0) {
            float* op = this->stateOverride.opacityValue;
            if (op != 0 && *op == 0.0f)
                return true;
            local18 = 1;
        }
    }
    else { sem = overrideSemantic; }
    if (sem != 0) {
        MaterialTechnique* tech = sem->GetTechnique();
        std::vector<MaterialPass*>* vec = (std::vector<MaterialPass*>*)tech->GetPasses();
        MaterialPass** base = vec->begin();
        unsigned int count;
        if (vec->first == 0) count = 0; else count = (unsigned int)(vec->last - vec->first);
        _ReadWriteBarrier();
        if ((unsigned&)count > index) {
            do {
                MaterialPass* pass = base[index];
                this->PreparePassBlock(pass, index);
                this->ApplyPassParameters(pass, index);
                MaterialParameterBlock* value = passes.AtOrDefault(index);
                if (!pass->Apply(p1, p2, p3, value, local18)) {
                    if (this->unk10 == 1) {
                        MaterialObjectManager* m = MaterialObjectManager::Get();
                        Multithreading::SynchSafePointer<int> obj = m->GetObject(&s_fallbackMaterialObjectName);
                        this->SetMaterialObject(&obj);
                        this->unk10 = 0;
                    }
                    break;
                }
                index++;
            } while (index < (unsigned&)count);
        }
        if (b8 && this->unk40 == 1)
            this->SetSemanticOverride(0, 0);
    }
    return false;
}
