#include "GuiFSCommand.h"
#include "Input/InputNameTable.h"  // verified class header (tools/adopt.py)

#include "Input.h"

class GuiMovie {
public:
    void SetFSCommandReturnValue(void* value);
};

struct FSCommandValue {
    int unk0;
    int unk4;
    double value;
};


// FUNCTION: 0x00521A40
void GuiFSCommand::GetGameStateValue_Float(GuiMovie* movie, const char* name)
{
    int id;
    id = Input::InputNameTable::Get()->GetId(name);
    float f = Input::Get()->FloatValue(&id);
    FSCommandValue ret;
    ret.unk0 = 3;
    ret.value = (double)f;
    movie->SetFSCommandReturnValue(&ret);
}
