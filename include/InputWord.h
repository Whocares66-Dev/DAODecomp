#pragma once

namespace ECBase
{
class ECString;
}

class InputWord
{
  public:
    __forceinline InputWord()
    {
    }
    InputWord(const unsigned int &encoded);              // 0x00A12A40
    unsigned int *SetKeyboard(const unsigned int &code); // 0x00880740
    unsigned int *MakeKeyboard(unsigned int *code, unsigned int *mods);
    unsigned int *MakeKeyboard(const unsigned int &code, const unsigned int &mods);
    unsigned int *MakeMouse(unsigned int *code, unsigned int *mods);
    unsigned int *MakeAxis(unsigned int *code);
    unsigned int *MakeMouse(const unsigned int &code, const unsigned int &mods);
    unsigned int *SetMouse(const unsigned int &code);
    unsigned int *MakeAxis(const unsigned int &code);
    unsigned int *MakeGamepad(unsigned int *code);
    unsigned int *MakeGamepad(const unsigned int &code);
    unsigned int *StripModifiers(unsigned int *out) const;
    int GetCode();
    unsigned int GetModifiers() const;
    unsigned int *SetKeyboard(const unsigned int *code);
    unsigned int *SetMouse(const unsigned int *code);
    unsigned int GetState() const;
    InputWord *CopyDword(const InputWord *src); // 0x00A12A40 (returns this; the folded Stub::CopyDword)
    static InputWord *__cdecl Validated(InputWord *out, unsigned int unused, InputWord *word);
    unsigned int *Parse(ECBase::ECString *text);
    ECBase::ECString ToIniText() const;
    ECBase::ECString ToDisplayText() const; // 0x00881090
    union {
        unsigned int value;
        unsigned int word;
        unsigned short unk0;
    };
};
