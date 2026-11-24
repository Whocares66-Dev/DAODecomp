#include "ECBase/ECString.h"
// Candidate for 0x0051B3A0 GuiFSCommand::Warning. Check: python tools/daocheck.py <this file>



class GuiFSCommand {
public:
    static void Warning(int unused, const char* text);
};

// FUNCTION: 0x0051B3A0
void GuiFSCommand::Warning(int unused, const char* text)
{
    ECBase::ECString local(text);
}
