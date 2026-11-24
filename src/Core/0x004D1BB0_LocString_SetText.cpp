#include <LocString.h>


// FUNCTION: 0x004D1BB0
void LocString::SetText(const ECBase::ECString& text)
{
    this->text = text;
    unk0 = 1;
    hasText = 1;
    isLiteral = 1;
}
