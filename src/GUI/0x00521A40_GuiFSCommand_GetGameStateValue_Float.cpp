#include "Input/InputNameTable.h"  // verified class header (tools/adopt.py)
namespace std {
template<class CharT> struct basic_string {
    basic_string(const char* text);
    ~basic_string();
    int unk0[7];
};
}

namespace Input {
class Input {
public:
    float FloatValue() const;
};
Input* __stdcall Get(int* id);
}

class GuiMovie {
public:
    void SetFSCommandReturnValue(void* value);
};

struct FSCommandValue {
    int unk0;
    int unk4;
    double value;
};

class GuiFSCommand {
public:
    static void GetGameStateValue_Float(GuiMovie* movie, const char* name);
};

// FUNCTION: 0x00521A40
void GuiFSCommand::GetGameStateValue_Float(GuiMovie* movie, const char* name)
{
    int id;
    {
        std::basic_string<wchar_t> wname(name);
        id = static_cast<Input::InputNameTable*>(Input::InputNameTable::Get())->GetId(&wname);
    }
    float f = Input::Get(&id)->FloatValue();
    FSCommandValue ret;
    ret.unk0 = 3;
    ret.value = (double)f;
    movie->SetFSCommandReturnValue(&ret);
}
