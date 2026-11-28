#include "General/Token.h"
#include "SmartData/TokenManager.h"

// From src/Core/0x00650F70_General_Token_GetValue.cpp
// FUNCTION: 0x00650F70
// The token is the manager: GetObject 0x005C6230 is TokenManager's, called with
// this; the key's id comes from the member table at +4 (slot 6, GetMemberId).
unsigned int General::Token::GetValue(unsigned int key)
{
    SmartData::TokenManager *manager = (SmartData::TokenManager *)this;
    SmartData::IAttribute *tokens = &manager->tokens;
    return (unsigned int)manager->GetObject(tokens->GetMemberId((void *)key));
}

// From src/Core/0x0086FEA0_General_Token_Token.cpp
// FUNCTION: 0x0086FEA0 General::Token::~Token

// Force emission of the inline destructor for the per-file byte verifier.
// Disabling inlining here also emits the scalar deleting destructor/vftable.
#pragma inline_depth(0)
void dao_emit_Token_destructor(General::Token *token)
{
    token->General::Token::~Token();
}
#pragma inline_depth()
