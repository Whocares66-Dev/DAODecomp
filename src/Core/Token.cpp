#include "../../include/General/Token.h"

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
    void* pvVar1 = inner.Resolve(key);
    SmartData::TokenManager* mgr = (SmartData::TokenManager*)this;
    pvVar1 = mgr->GetObject((unsigned int)pvVar1);
    return (unsigned int)pvVar1;
}

// From src/Core/0x0086FEA0_General_Token_Token.cpp
// FUNCTION: 0x0086FEA0
General::Token::~Token() {}


