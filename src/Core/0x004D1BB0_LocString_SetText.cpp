#include <LocString.h>


// FUNCTION: 0x004D1BB0
void LocString::SetText(const wchar_t* text)
{
    this->text.operator=(text);
    unk0 = 1;
    hasText = 1;
    isLiteral = 1;
}
