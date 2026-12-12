#pragma once

namespace ECBase
{
class ECString;
}

class InputWord
{
  public:
    InputWord()
    {
    }
    static InputWord Unbound()
    {
        InputWord key;
        key.value = 0;
        return key;
    }
    bool operator<(const InputWord &other) const
    {
        return value < other.value;
    }
    InputWord(const unsigned int &encoded); // 0x00A12A40
    InputWord *MakeKeyboard(unsigned int *code, unsigned int *mods);
    InputWord *MakeKeyboard(const unsigned int &code, const unsigned int &mods);
    InputWord *MakeMouse(unsigned int *code, unsigned int *mods);
    InputWord *MakeAxis(unsigned int *code);
    InputWord *MakeMouse(const unsigned int &code, const unsigned int &mods);
    InputWord *MakeAxis(const unsigned int &code);
    InputWord *MakeGamepad(unsigned int *code);
    InputWord *MakeGamepad(const unsigned int &code);
    InputWord *StripModifiers(InputWord *out) const;
    int GetCode() const;
    unsigned int GetModifiers() const;
    InputWord *SetKeyboard(const unsigned int &code); // 0x00880740
    InputWord *SetMouse(const unsigned int &code);    // 0x00880760
    unsigned int GetState() const;
    InputWord *CopyDword(const InputWord *src); // 0x00A12A40 (returns this; the folded Stub::CopyDword)
    static InputWord *__cdecl Validated(InputWord *out, const InputWord *first, InputWord *word);
    InputWord *Parse(ECBase::ECString *text);
    ECBase::ECString ToIniText() const;
    ECBase::ECString ToDisplayText() const; // 0x00881090
    union {
        unsigned int value;
        unsigned int word;
        unsigned short code;
    };
};
