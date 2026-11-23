#pragma once
// The owner's constructor helper calls the base's kind field by its known name.
#pragma push_macro("unk4")
#undef unk4
#define unk4 kind
#include "Graphics/MaterialBuilderTemp.h"
#pragma pop_macro("unk4")

namespace Graphics {

#if !defined(DAO_DECL_MATERIALUNKNOWNTEMP) || defined(MaterialUnknownTemp) || defined(std) || defined(ECBase)
#if !defined(MaterialUnknownTemp) && !defined(std) && !defined(ECBase)
#define DAO_DECL_MATERIALUNKNOWNTEMP
#endif
class MaterialUnknownTemp : public ::Graphics::MaterialBuilderTemp {
public:
    MaterialUnknownTemp() throw();
    virtual void Build() {}
    virtual void ReadAttributes(const wchar_t** attributes) {}
};
#endif

}




