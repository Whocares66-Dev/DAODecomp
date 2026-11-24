#pragma once

// The owner includes VC8's string definition before this header.
#if defined(_XSTRING_) && !defined(std) && !defined(DAO_DECL_WSTRING)
#define DAO_DECL_WSTRING
#endif

// Keep the canonical base available to later includes in this translation unit.
#pragma push_macro("MaterialBuilderTemp")
#undef MaterialBuilderTemp
#include "Graphics/MaterialBuilderTemp.h"

#if !defined(DAO_DECL_GLOBAL_STRING) || defined(String) || defined(std) || defined(ECBase)
#if !defined(String) && !defined(std) && !defined(ECBase)
#define DAO_DECL_GLOBAL_STRING
#endif
class String {
public:
    int WideToLong();
    int unk0;
    wchar_t* ptr4;
    int pad8[3];
    unsigned int size;
    unsigned int res;
};
#endif


namespace ECBase { class ECString; }

namespace Graphics {

#if !defined(DAO_DECL_MATERIALLOGICTESTTEMP) || defined(MaterialLogicTestTemp) || defined(std) || defined(ECBase)
#if !defined(MaterialLogicTestTemp) && !defined(std) && !defined(ECBase)
#define DAO_DECL_MATERIALLOGICTESTTEMP
#endif
class MaterialLogicTestTemp : public ::Graphics::MaterialBuilderTemp {
public:
    virtual void Build();  /* override slot 1, not yet matched, named after Graphics::MaterialEffectParamTemp::Build */
    virtual void ReadAttributes(const wchar_t** attributes);  // override slot 2, matched, 0x0050B1E0
    virtual void vf10();  /* new slot 4, not yet matched */
    MaterialLogicTestTemp() throw();
    void SetShaderModel(const void* value);
    void SetDetail(String* value);
    void SetShaderModel(const ECBase::ECString& value);
    void SetDetail(const ECBase::ECString& value) throw();
    int unk8;  // +0x8 own, 4 files
};
#endif

}

#pragma pop_macro("MaterialBuilderTemp")
