#pragma once
#include "Graphics/MaterialBuilderTemp.h"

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




