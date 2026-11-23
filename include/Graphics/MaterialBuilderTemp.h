#pragma once
#include "VC8StringFwd.h"

namespace Graphics {

class MaterialBuilderTemp {
public:
    MaterialBuilderTemp(unsigned int kind);
    virtual ~MaterialBuilderTemp() {}
    virtual void Build() = 0;
    virtual void ReadAttributes(const wchar_t** attributes) = 0;
    virtual unsigned GetKind() { return kind; }
    void SetName(const VC8WideString& name);
    unsigned int kind;
};

}
