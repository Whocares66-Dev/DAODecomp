#include "../../include/General/Token.h"

// GetValue reaches a secondary interface at this + 4. It is not storage
// owned by the four-byte Token base. Keep this call view local.
namespace General {
class TokenInner {
public:
    virtual void vf0();
    virtual void vf4();
    virtual void vf8();
    virtual void vfC();
    virtual void vf10();
    virtual void vf14();
    virtual void* Resolve(unsigned int key);
};
}

namespace SmartData {
class TokenManager {
public:
    void* GetObject(unsigned int key);
};
}

// From src/Core/0x00650F70_General_Token_GetValue.cpp
// FUNCTION: 0x00650F70
unsigned int General::Token::GetValue(unsigned int key)
{
    void* pvVar1 = reinterpret_cast<General::TokenInner*>(this + 1)->Resolve(key);
    SmartData::TokenManager* mgr = (SmartData::TokenManager*)this;
    pvVar1 = mgr->GetObject((unsigned int)pvVar1);
    return (unsigned int)pvVar1;
}

// From src/Core/0x0086FEA0_General_Token_Token.cpp
// FUNCTION: 0x0086FEA0 General::Token::~Token

// Force emission of the inline destructor for the per-file byte verifier.
// Disabling inlining here also emits the scalar deleting destructor/vftable.
#pragma inline_depth(0)
void dao_emit_Token_destructor(General::Token* token)
{
    token->General::Token::~Token();
}
#pragma inline_depth()
