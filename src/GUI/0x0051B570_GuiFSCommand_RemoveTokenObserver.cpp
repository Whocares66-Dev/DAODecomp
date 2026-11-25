#include "GuiFSCommand.h"
#include "ECBase/ECString.h"
// Candidate for 0x0051B570 GuiFSCommand::RemoveTokenObserver. Check: python tools/daocheck.py <this file>



class GuiMovie {
public:
    void RemoveTokenObserver(const ECBase::ECString& label);
};


// FUNCTION: 0x0051B570
void GuiFSCommand::RemoveTokenObserver(GuiMovie* movie, const char* name)
{
    movie->RemoveTokenObserver(ECBase::ECString(name));
}
