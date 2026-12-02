// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "gfx/GFxEditTextCharacter.h"
#include "gfx/GFxPlayerImpl.h"

// FUNCTION: 0x0092E220
GFxEditTextCharacter::~GFxEditTextCharacter()
{
    delete pImageDescAssoc;
    pImageDescAssoc = 0;
    pDocument->Close();
    delete pShadow;
}

// FUNCTION: 0x0092AAB0 GFxEditTextCharacter::GetTextValue
