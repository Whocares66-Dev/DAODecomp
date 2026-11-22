extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
extern "C" void __cdecl _invalid_parameter_noinfo();
#include <wchar.h>
#include "XMLParser2/IBuilder.h"
namespace std
{
    template<class T> struct _Vector_const_iterator
    {
        void* owner;
        T* ptr;
        __declspec(noalias) T& operator*();
        __declspec(noalias) _Vector_const_iterator& operator++();
        __declspec(noalias) bool operator!=(const _Vector_const_iterator&) const;
    };
    template<class T> struct vector
    {
        typedef _Vector_const_iterator<T> iterator;
        int proxy;
        T* first;
        T* last;
        T* endp;
        vector(unsigned);
        ~vector()
        {
            _Tidy();
        }
        void _Tidy() throw();
        unsigned size() const;
        __declspec(noalias) iterator begin();
        __declspec(noalias) iterator end();
        void push_back(const T&);
    };
    struct wstring
    {
        int alloc;
        union
        {
            wchar_t* ptr;
            wchar_t buf[8];
        };
        unsigned size, capacity;
        const wchar_t* c_str() const
        {
            if (capacity >= 8) return ptr;
            else
            {
                _ReadWriteBarrier();
                return buf;
            }
        }
    };
}
namespace ECBase
{
    template<class T> struct ECDynArray : std::vector<T>
    {
        T* At(unsigned);
        void RemoveAt(unsigned);
        static T s_default;
        unsigned count() const
        {
            return !this->first ? 0 : this->last-this->first;
        }
        T& operator[](unsigned i)
        {
            if (!(i < count())) _invalid_parameter_noinfo();
            return this->first[i];
        }
        T& at(unsigned i)
        {
            return i < count() ? (*this)[i] : s_default;
        }
    };
}
namespace Multithreading
{
    template<class T> struct SynchSafePointer
    {
        T* p;
        int weak;
        ~SynchSafePointer()
        {
            Release();
        }
        void Release();
    };
}
struct ResourceHandle
{
    ResourceHandle& operator=(const Multithreading::SynchSafePointer<int>&);
    int a,b;
};
namespace Graphics
{
    class MaterialArtParameter;
    class MaterialParam;
    class MaterialBuilderTemp
    {
        public:
        virtual ~MaterialBuilderTemp();
        virtual void Build();
        virtual void ReadAttributes(const wchar_t**);
        virtual unsigned GetKind();
        int kind;
    };
    class MaterialTemp : public MaterialBuilderTemp
    {
        public:
        virtual void SetName(const std::wstring&);
        virtual void AddSemantic(unsigned);
        virtual Multithreading::SynchSafePointer<int> GetMaterial();
    };
    class MaterialSemanticTemp : public MaterialBuilderTemp
    {
        public:
        virtual void vf10();
        virtual void vf14();
        virtual void vf18();
        virtual void SetName(const std::wstring&);
        virtual void SetRenderClass(wchar_t*);
        virtual void SetLogic(void*);
    };
    class MaterialLogicTemp : public MaterialBuilderTemp
    {
        public:
        virtual void vf10();
        virtual void* vf14();
        virtual void SetName(const std::wstring&);
        virtual void SetTechnique(void*);
        virtual void AddPass(unsigned);
        virtual void AddTestFlags(unsigned);
    };
    class MaterialPassTemp : public MaterialBuilderTemp
    {
        public:
        virtual void vf10();
        virtual void vf14();
        virtual void vf18();
        virtual void vf1C();
        virtual void vf20();
        virtual void SetName(const std::wstring&);
        virtual void SetVertexShader(const std::wstring&);
        virtual void SetPixelShader(const std::wstring&);
        virtual void SetEffectID(const std::wstring&);
        virtual void AddParam(MaterialArtParameter*,bool);
        virtual void AddInternalParam(MaterialParam*,bool);
        virtual void AddRequiredStream(void*);
        void AddEffectStage(void*);
    };
    class MaterialTechniqueTemp : public MaterialBuilderTemp
    {
        public:
    virtual void vf10();
        virtual void vf14();
        virtual void SetName(const std::wstring&);
        virtual void AddPass(unsigned);
    };
    class MaterialParamSetTemp : public MaterialBuilderTemp
    {
        public:
    void AddInternalParam(unsigned);
        void CreateInternalParams(void*);
        void CreateParams(void*);
    };
    class MaterialLogicTestTemp : public MaterialBuilderTemp
    {
        public:
    virtual unsigned GetFlags();
    };
    class MaterialParamTemp : public MaterialBuilderTemp
    {
        public:
    virtual MaterialArtParameter* GetParam();
    };
    class MaterialInternalParamTemp : public MaterialBuilderTemp
    {
        public:
    virtual MaterialParam* GetParam();
    };
    class MaterialEffectParamTemp : public MaterialBuilderTemp
    {
        public:
    virtual MaterialParam* GetParam();
        int pad8[(0xbc-8)/4];
        MaterialArtParameter* artParam;
    };
    class MaterialRequiredStreamTemp : public MaterialBuilderTemp
    {
        public:
    virtual void* GetResult();
    };
    class MaterialBuilderXML2 : public XMLParser2::IBuilder
    {
        public:
        virtual ~MaterialBuilderXML2();
        virtual void StartElement(unsigned short*,unsigned short**);
        virtual void EndElement(unsigned short*);
        virtual void CharacterData(const wchar_t*,int);
        virtual Multithreading::SynchSafePointer<int> TakeResult();
        ResourceHandle data4;
        bool unkC;
        char padD[3];
        ECBase::ECDynArray<MaterialBuilderTemp*> vec10;
        bool unk20;
        char pad21[3];
        void* parser;
        bool unk28;
        char pad29[3];
        std::vector<MaterialBuilderTemp*> vec2c;
        void* FindParamSet(const wchar_t*);
    };
}
// FUNCTION: 0x0050C7E0
void Graphics::MaterialBuilderXML2::EndElement(unsigned short* name)
{
    MaterialBuilderXML2* self = this;
    if (!_wcsicmp((const wchar_t*)name,L"Meta"))
    {
        unk28 = false;
        return;
    }
    MaterialBuilderTemp* child = vec10.at(vec10.count()-1);
    if (child->GetKind() & 1)
    {
        child->Build();
        if (!unk20) data4 = ((MaterialTemp*)child)->GetMaterial();
        delete child;
        unkC = true;
        goto finish;
    }
    if (child->GetKind() & 2)
    {
        child->Build();
        MaterialBuilderTemp* parent = *vec10.At(vec10.count()-2);
        if (parent->GetKind() & 1) ((MaterialTemp*)parent)->AddSemantic((unsigned)child);
        else goto discard;
        goto finish;
    }
    if (child->GetKind() & 4)
    {
        child->Build();
        MaterialBuilderTemp* parent = *vec10.At(vec10.count()-2);
        if (parent->GetKind() & 2) ((MaterialSemanticTemp*)parent)->SetLogic(child);
        else if (parent->GetKind() & 4) ((MaterialLogicTemp*)parent)->AddPass((unsigned)child);
        else goto discard;
        goto finish;
    }
    if (child->GetKind() & 0x200)
    {
        child->Build();
        {
            MaterialBuilderTemp* parent = *vec10.At(vec10.size()-2);
            if (parent->GetKind() & 4) ((MaterialLogicTemp*)parent)->AddTestFlags(((MaterialLogicTestTemp*)child)->GetFlags());
        }
        discard: _ReadWriteBarrier();
        delete child;
        goto finish;
    }
    if (child->GetKind() & 8)
    {
        child->Build();
        MaterialBuilderTemp* parent = *vec10.At(vec10.size()-2);
        if (parent->GetKind() & 4) ((MaterialLogicTemp*)parent)->SetTechnique(child);
        else delete child;
        goto finish;
    }
    if (child->GetKind() & 16)
    {
        child->Build();
        MaterialBuilderTemp* parent = *vec10.At(vec10.size()-2);
        if (parent->GetKind() & 8) ((MaterialTechniqueTemp*)parent)->AddPass((unsigned)child);
        else delete child;
        goto finish;
    }
    if (child->GetKind() & 32)
    {
        child->Build();
        MaterialBuilderTemp* parent = *vec10.At(vec10.size()-2);
        if (parent->GetKind() & 16)
        {
            if (((MaterialParamTemp*)child)->GetParam())
            {
                ((MaterialPassTemp*)parent)->AddParam(((MaterialParamTemp*)child)->GetParam(),false);
                delete child;
            }
            else goto discard;
        }
        else if (parent->GetKind() & 0x1000) ((MaterialTechniqueTemp*)parent)->MaterialTechniqueTemp::AddPass((unsigned)child);
        else goto discard;
        goto finish;
    }
    if (child->GetKind() & 64)
    {
        child->Build();
        MaterialBuilderTemp* parent = *vec10.At(vec10.size()-2);
        if (parent->GetKind() & 16)
        {
            if (((MaterialInternalParamTemp*)child)->GetParam())
            {
                ((MaterialPassTemp*)parent)->AddInternalParam(((MaterialInternalParamTemp*)child)->GetParam(),false);
                delete child;
            }
            else goto discard;
        }
        else if (parent->GetKind() & 0x1000) ((MaterialParamSetTemp*)parent)->AddInternalParam((unsigned)child);
        else goto discard;
        goto finish;
    }
    if (child->GetKind() & 0x800)
    {
        child->Build();
        MaterialBuilderTemp* parent = *vec10.At(vec10.size()-2);
        if (parent->GetKind() & 16)
        {
            MaterialParam* p = ((MaterialEffectParamTemp*)child)->GetParam();
            MaterialArtParameter* q = ((MaterialEffectParamTemp*)child)->artParam;
            if(p) ((MaterialPassTemp*)parent)->AddInternalParam((MaterialParam*)p,false);
            if(q) ((MaterialPassTemp*)parent)->AddParam(q,false);
            delete child;
        }
        goto finish;
    }
    if (child->GetKind() & 0x80)
    {
        child->Build();
        MaterialBuilderTemp* parent = *vec10.At(vec10.size()-2);
        if (parent->GetKind() & 16) ((MaterialPassTemp*)parent)->AddRequiredStream(((MaterialRequiredStreamTemp*)child)->GetResult());
        delete child;
        goto finish;
    }
    if (child->GetKind() & 0x400)
    {
        child->Build();
        MaterialBuilderTemp* parent = *vec10.At(vec10.size()-2);
        if (parent->GetKind() & 16) ((MaterialPassTemp*)parent)->AddEffectStage((char*)child+8);
        delete child;
        goto finish;
    }
    if (child->GetKind() & 0x1000)
    {
        child->Build();
        MaterialBuilderTemp* parent = *vec10.At(vec10.size()-2);
        if (parent->GetKind() & 1)
        {
            MaterialBuilderTemp* entry = child;
            vec2c.push_back(entry);
        }
        goto finish;
    }
    if (child->GetKind() & 0x2000)
    {
        child->Build();
        MaterialBuilderTemp* parent = *vec10.At(vec10.size()-2);
        if (parent->GetKind() & 16)
        {
            MaterialParamSetTemp* set = (MaterialParamSetTemp*)self->FindParamSet(((std::wstring*)((char*)child+8))->c_str());
            if (set)
            {
                std::vector<void*> internal(0);
                set->CreateInternalParams(&internal);
                for (std::vector<void*>::iterator it=internal.begin(); it != internal.end(); ++it) ((MaterialPassTemp*)parent)->AddInternalParam((MaterialParam*)*it,true);
                std::vector<void*> params(0);
                set->CreateParams(&params);
                for (std::vector<void*>::iterator it=params.begin(); it != params.end(); ++it) ((MaterialPassTemp*)parent)->AddParam((MaterialArtParameter*)*it,true);
            }
        }
        delete child;
        goto finish;
    }
    {
        child = *vec10.At(vec10.size()-1);
        child->Build();
        delete child;
    }
    finish:
    vec10.RemoveAt(vec10.count()-1);
}
