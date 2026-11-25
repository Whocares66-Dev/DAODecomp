#include "GuiFSCommand.h"
#include "ECBase/ECString.h"
// Candidate for 0x0051C420 GuiFSCommand::SetCursor. Check: python tools/daocheck.py <this file>



class GuiCursorHost {
public:
    int pad0[0xe4 / 4];
    ECBase::ECString cursor;
};


// FUNCTION: 0x0051C420
void GuiFSCommand::SetCursor(GuiCursorHost* host, const char* text)
{
    ECBase::ECString local(text);
    host->cursor = local;
}
