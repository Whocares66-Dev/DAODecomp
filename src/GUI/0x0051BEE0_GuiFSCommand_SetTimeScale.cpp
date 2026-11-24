#include "ECBase/ECString.h"



class GuiMovie {
public:
    void SetTimeScale(float scale);
};

class GuiFSCommand {
public:
    static void SetTimeScale(GuiMovie* movie, const char* text);
};

// FUNCTION: 0x0051BEE0
void GuiFSCommand::SetTimeScale(GuiMovie* movie, const char* text)
{
    ECBase::ECString str(text);
    ECBase::ECString* s = reinterpret_cast<ECBase::ECString*>(&str);
    movie->SetTimeScale(s->WideToFloat());
}
