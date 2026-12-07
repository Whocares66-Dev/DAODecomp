#pragma once
#include <windows.h>
#include <stdarg.h>
#include <stddef.h>
#include <LocString.h>
class CCParty;
void *__cdecl operator new(unsigned int);
class CEzLcd; // Only a pointer is stored here; implementation includes
              // CEzLcd.h.

class CKeyboardLCD
{
  public:
    virtual ~CKeyboardLCD(); // slot 0, 0x005D94F0
    CKeyboardLCD();
    void Refresh();
    static void FormatText(wchar_t *buffer, const wchar_t *format, ...);
    void Initialize();
    void UpdateCharacterInfo(CCParty *party, float dt, unsigned char force);
    void ShowLoading();
    CEzLcd *lcd;                         // +0x4
    int characterNameText;               // +0x8
    int healthText;                      // +0xC
    int manaOrStaminaText;               // +0x10
    float characterUpdateElapsedSeconds; // +0x14
    int leftStatBitmapControl;           // +0x18
    int rightStatBitmapControl;          // +0x1C
    int firstPageBitmapControl;          // +0x20
    HBITMAP leftStatBitmap;              // +0x24
    HBITMAP rightStatBitmap;             // +0x28
    HBITMAP firstPageBitmap;             // +0x2C
};
