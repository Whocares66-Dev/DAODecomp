#pragma once

namespace std {

#if !defined(DAO_DECL_WSTRING) || defined(wstring) || defined(std) || defined(ECBase)
#if !defined(wstring) && !defined(std) && !defined(ECBase)
#define DAO_DECL_WSTRING
#endif
class wstring {
public:
    wstring();
    ~wstring();
    void operator=(const wstring& other);
    char storage[28];
};
#endif

}

// Preserve the string lifetime and storage before the base header declares its helpers.
#include "Graphics/MaterialBuilderTemp.h"

inline Graphics::MaterialBuilderTemp::~MaterialBuilderTemp() {}

namespace Graphics {

#if !defined(DAO_DECL_MATERIALPARAMSETREF) || defined(MaterialParamSetRef) || defined(std) || defined(ECBase)
#if !defined(MaterialParamSetRef) && !defined(std) && !defined(ECBase)
#define DAO_DECL_MATERIALPARAMSETREF
#endif
class MaterialParamSetRef : public MaterialBuilderTemp {
public:

    std::wstring name;
    MaterialParamSetRef();
    virtual ~MaterialParamSetRef();
    virtual void Build();
    virtual void ReadAttributes(const wchar_t** attributes);
};
#endif

}

