#include "Renderer/SQProgramBuilderXML2.h"

namespace Renderer {
bool __stdcall StripHashComment(wchar_t* text);
}

// FUNCTION: 0x00473F60
void Renderer::SQProgramBuilderXML2::CharacterData(const wchar_t* text, int len)
{
    if (GetCurrentState() == 3)
        return;
    if (GetCurrentState() != 2)
        return;
    int i = 0;
    while (text[i] == L'\t' || text[i] == L'\n' || text[i] == L' ') {
        ++i;
        if (i >= len)
            return;
    }
    int count = (len - i) * 2;
    if (count >= 0x200) {
        len = 3;
        items.push_back(len);
        field40 = 3;
        count = 0x1fe;
    }
    memcpy(s_characterData, text + i, count);
    s_characterData[count / 2] = 0;
    if (((bool (__thiscall*)(SQProgramBuilderXML2*, wchar_t*))&StripHashComment)(this, s_characterData) == true) {
        int n = ((int (__thiscall*)(SQProgramBuilderXML2*, wchar_t*))&SplitInstructions)(this, s_characterData);
        if (n > 0) {
            unsigned short* p = reinterpret_cast<unsigned short*>(s_instructionLines);
            int k = n;
            do {
                ParseInstruction(p);
                p += 0x200;
                k -= 1;
            } while (k != 0);
        }
    }
}
