#include <windows.h>
#include <string.h>
#include <wchar.h>
class CLCDText
{
  public:
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void SetFont(LOGFONTW *font);
    char pad4[0x4c];
    HFONT unk50;
    void FUN_0089AE30(const wchar_t *name);
};
// Copies the font face name into the current font and applies it.
// FUNCTION: 0x0089AE30
void CLCDText::FUN_0089AE30(const wchar_t *name)
{
    if (name)
    {
        LOGFONTW font;
        memset(&font, 0, sizeof(font));
        GetObjectW(unk50, sizeof(font), &font);
        wcsncpy_s(font.lfFaceName, 32, name, 32);
        SetFont(&font);
    }
}
