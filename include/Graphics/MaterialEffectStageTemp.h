#pragma once
#include "Graphics/MaterialBuilderTemp.h"
namespace std {

#if !defined(DAO_DECL_WSTRING) || defined(wstring) || defined(std) || defined(ECBase)
#if !defined(wstring) && !defined(std) && !defined(ECBase)
#define DAO_DECL_WSTRING
#endif
struct wstring {
    int pad[7];
    wstring();
    ~wstring();
};
#endif

}
namespace ECBase {

#if !defined(DAO_DECL_ECSTRING) || defined(ECString) || defined(std) || defined(ECBase)
#if !defined(ECString) && !defined(std) && !defined(ECBase)
#define DAO_DECL_ECSTRING
#endif
class ECString : public std::wstring {
public:
    void Assign(const wchar_t* s);
};
#endif

}
namespace Graphics {




#if !defined(DAO_DECL_MATERIALEFFECTSTAGETEMP) || defined(MaterialEffectStageTemp) || defined(std) || defined(ECBase)
#if !defined(MaterialEffectStageTemp) && !defined(std) && !defined(ECBase)
#define DAO_DECL_MATERIALEFFECTSTAGETEMP
#endif
class MaterialEffectStageTemp : public ::Graphics::MaterialBuilderTemp {
public:
    MaterialEffectStageTemp();
    virtual ~MaterialEffectStageTemp();
    virtual void Build();
    virtual void ReadAttributes(const wchar_t** attributes);
    ECBase::ECString name;

};
#endif

}

