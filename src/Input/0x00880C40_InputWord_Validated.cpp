class InputWord {
public:
    unsigned int value;
    int GetCode();
    void CopyDword(const InputWord* src);
    static InputWord* __cdecl Validated(InputWord* out, unsigned int unused, InputWord* word);
};
int InputWord::GetCode() { return (unsigned short)value; }
namespace InputCode {
bool IsKeyboardButton(unsigned int code) { return true; }
bool IsMouseButton(unsigned int code) { if(code!=12 && code!=13 && code!=14 && code!=15 && code!=16 && code!=17 && code!=18 && code!=19) return false; return true; }
bool IsGamepadButton(unsigned int code) { return code <= 31; }
}

// FUNCTION: 0x00880C40
InputWord* __cdecl InputWord::Validated(InputWord* out, unsigned int unused, InputWord* word) {
    if (word->value != 0) {
        unsigned int kind = word->value & 0xf0000000;
        if ((word->value & 0xf0000000) == 0x10000000 && InputCode::IsKeyboardButton(word->GetCode())) goto copy;
        if ((word->value & 0xf0000000) == 0x20000000 && InputCode::IsMouseButton(word->GetCode())) goto copy;
        if ((word->value & 0xf0000000) == 0x40000000 && InputCode::IsGamepadButton(word->GetCode())) goto copy;
        out->value = 0;
        return out;
    }
copy:
    out->CopyDword(word);
    return out;
}

