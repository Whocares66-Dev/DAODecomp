#include <wchar.h>
#include <new>
#include "XMLParser2/IBuilder.h"

namespace Multithreading {
template<class T> class SynchSafePointer {
public:
    SynchSafePointer(T*);
    SynchSafePointer(const SynchSafePointer&);
    ~SynchSafePointer();
    int unk0, unk4;
};

class SynchSafePointerListBase {
public:
    virtual ~SynchSafePointerListBase();
    int strongCount;
    int pad08[12];
};

template<class T> class SynchSafePointerList : public virtual SynchSafePointerListBase {
public:
    SynchSafePointerList();
    ~SynchSafePointerList();
};
}

namespace std {
template<class T> class vector {
public:
    int pad;
    T* first;
    T* last;
    T* end;
    unsigned size();
    __declspec(noalias) void push_back(const T&);

    __forceinline unsigned Count() const {
        if (!first)
            return 0;
        return static_cast<unsigned>(last - first);
    }

    __forceinline unsigned Add(T value) {
        reinterpret_cast<vector<unsigned>*>(this)->push_back(reinterpret_cast<unsigned>(value));
        return Count() - 1;
    }
};
}

namespace ECBase {
template<class T> class ECDynArray : public std::vector<T> {
public:
    T* At(unsigned);
    T* Back();
    void DeleteAll(bool);
};
}

namespace Graphics {
class IMemoryFootprint {
public:
    virtual ~IMemoryFootprint();
    virtual void GetMemoryFootprint(int*, int*) = 0;
};

class Material : public Multithreading::SynchSafePointerList<Material>, public IMemoryFootprint {
public:
    Material();
    virtual ~Material();
    virtual void GetMemoryFootprint(int*, int*);
    int pad08[14];
};

class MaterialBuilderTemp {
public:
    virtual ~MaterialBuilderTemp();
    virtual void Build();
    virtual void ReadAttributes(wchar_t**);
    virtual unsigned vf0C();
    int unk4;
};

class MaterialTemp : public MaterialBuilderTemp {
public:
    MaterialTemp(Multithreading::SynchSafePointer<Material>);
    int pad08[13];
};

class MaterialUnknownTemp : public MaterialBuilderTemp {
public:
    MaterialUnknownTemp() throw();
};

class MaterialLogicTestTemp : public MaterialBuilderTemp {
public:
    MaterialLogicTestTemp() throw();
    int unk8;
};

class MaterialSemanticTemp : public MaterialBuilderTemp {
public:
    MaterialSemanticTemp();
    int pad08[(0x48 - 8) / 4];
};

class MaterialLogicTemp : public MaterialBuilderTemp {
public:
    MaterialLogicTemp();
    int pad08[(0x40 - 8) / 4];
};

class MaterialTechniqueTemp : public MaterialBuilderTemp {
public:
    MaterialTechniqueTemp();
    int pad08[(0x38 - 8) / 4];
};

class MaterialPassTemp : public MaterialBuilderTemp {
public:
    MaterialPassTemp();
    int pad08[(0xec - 8) / 4];
};

class MaterialParamTemp : public MaterialBuilderTemp {
public:
    MaterialParamTemp();
    int pad08[(0xd8 - 8) / 4];
};

class MaterialInternalParamTemp : public MaterialBuilderTemp {
public:
    MaterialInternalParamTemp();
    int pad08[(0x68 - 8) / 4];
};

class MaterialEffectParamTemp : public MaterialBuilderTemp {
public:
    MaterialEffectParamTemp();
    int pad08[(0xc0 - 8) / 4];
};

class MaterialRequiredStreamTemp : public MaterialBuilderTemp {
public:
    MaterialRequiredStreamTemp();
    int pad08[(0x24 - 8) / 4];
};

class MaterialEffectStageTemp : public MaterialBuilderTemp {
public:
    MaterialEffectStageTemp();
    int pad08[(0x24 - 8) / 4];
};

class MaterialParamSetTemp : public MaterialBuilderTemp {
public:
    MaterialParamSetTemp();
    int pad08[(0x44 - 8) / 4];
};

class MaterialParamSetRef : public MaterialBuilderTemp {
public:
    MaterialParamSetRef();
    int pad08[(0x24 - 8) / 4];
};

class MaterialBuilderXML2 : public XMLParser2::IBuilder {
public:
    virtual ~MaterialBuilderXML2();
    virtual void StartElement(unsigned short* name, unsigned short** attrs);

    Multithreading::SynchSafePointer<Material> data4;
    char padC[4];
    ECBase::ECDynArray<MaterialBuilderTemp*> vec10;
    bool unk20;
    char pad21[3];
    void* xmlParser;
    bool unk28;
    char pad29[3];
    ECBase::ECDynArray<void*> vec2c;
};
}

// FUNCTION: 0x0050D090
void Graphics::MaterialBuilderXML2::StartElement(unsigned short* name, unsigned short** attrs)
{
    if (!_wcsicmp((const wchar_t*)name, L"Meta")) {
        unk28 = true;
        return;
    }
    if (!_wcsicmp((const wchar_t*)name, L"Material")) {
        if (vec10.Count()) return;
        vec2c.DeleteAll(false);
        if (unk20)
            vec10.Add(new MaterialTemp(data4));
        else
            vec10.Add(new MaterialTemp(Multithreading::SynchSafePointer<Material>(new Material)));
    } else if (!_wcsicmp((const wchar_t*)name, L"Semantic")) {
        if (!vec10.Count()) return;
        if ((*vec10.At(vec10.Count() - 1))->vf0C() & 1)
            vec10.Add(new MaterialSemanticTemp);
        else
            vec10.Add(new MaterialUnknownTemp);
    } else if (!_wcsicmp((const wchar_t*)name, L"Logic")) {
        if (!vec10.Count()) return;
        MaterialBuilderTemp* parent = *vec10.At(vec10.size() - 1);
        if ((parent->vf0C() & 2) || (parent->vf0C() & 4))
            vec10.Add(new MaterialLogicTemp);
        else
            vec10.Add(new MaterialUnknownTemp);
    } else if (!_wcsicmp((const wchar_t*)name, L"LogicTest")) {
        if (!vec10.size()) return;
        if ((*vec10.At(vec10.size() - 1))->vf0C() & 4)
            vec10.Add(new MaterialLogicTestTemp);
        else
            vec10.Add(new MaterialUnknownTemp);
    } else if (!_wcsicmp((const wchar_t*)name, L"Technique")) {
        if (!vec10.size()) return;
        if ((*vec10.At(vec10.size() - 1))->vf0C() & 4)
            vec10.Add(new MaterialTechniqueTemp);
        else
            vec10.Add(new MaterialUnknownTemp);
    } else if (!_wcsicmp((const wchar_t*)name, L"Pass")) {
        if (!vec10.size()) return;
        if ((*vec10.At(vec10.size() - 1))->vf0C() & 8)
            vec10.Add(new MaterialPassTemp);
        else
            vec10.Add(new MaterialUnknownTemp);
    } else if (!_wcsicmp((const wchar_t*)name, L"Parameter") || !_wcsicmp((const wchar_t*)name, L"ArtParameter")) {
        if (!vec10.size()) return;
        if ((*vec10.At(vec10.size() - 1))->vf0C() & 0x1010)
            vec10.Add(new MaterialParamTemp);
        else
            vec10.Add(new MaterialUnknownTemp);
    } else if (!_wcsicmp((const wchar_t*)name, L"InternalParameter")) {
        if (!vec10.size()) return;
        if ((*vec10.At(vec10.size() - 1))->vf0C() & 0x1010)
            vec10.Add(new MaterialInternalParamTemp);
        else
            vec10.Add(new MaterialUnknownTemp);
    } else if (!_wcsicmp((const wchar_t*)name, L"EffectParameter")) {
        if (!vec10.size()) return;
        if ((*vec10.At(vec10.size() - 1))->vf0C() & 0x10)
            vec10.Add(new MaterialEffectParamTemp);
        else
            vec10.Add(new MaterialUnknownTemp);
    } else if (!_wcsicmp((const wchar_t*)name, L"RequiredStreamData")) {
        if (!vec10.size()) return;
        if ((*vec10.At(vec10.size() - 1))->vf0C() & 0x10)
            vec10.Add(new MaterialRequiredStreamTemp);
        else
            vec10.Add(new MaterialUnknownTemp);
    } else if (!_wcsicmp((const wchar_t*)name, L"Stage")) {
        if (!vec10.size()) goto read;
        if ((*vec10.At(vec10.size() - 1))->vf0C() & 0x10)
            vec10.Add(new MaterialEffectStageTemp);
        else
            vec10.Add(new MaterialUnknownTemp);
    } else if (!_wcsicmp((const wchar_t*)name, L"ParameterSet")) {
        if (!vec10.size()) goto read;
        if ((*vec10.At(vec10.size() - 1))->vf0C() & 1)
            vec10.Add(new MaterialParamSetTemp);
        else
            vec10.Add(new MaterialUnknownTemp);
    } else if (!_wcsicmp((const wchar_t*)name, L"ParameterSetRef")) {
        if (!vec10.size()) goto read;
        if ((*vec10.At(vec10.size() - 1))->vf0C() & 0x10)
            vec10.Add(new MaterialParamSetRef);
        else
            vec10.Add(new MaterialUnknownTemp);
    } else {
        vec10.Add(new MaterialUnknownTemp);
    }
read:
    (*vec10.Back())->ReadAttributes((wchar_t**)attrs);
}
