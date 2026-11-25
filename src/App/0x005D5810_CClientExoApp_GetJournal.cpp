class Journal;

#include "CCModule.h"


#include "CClientExoApp.h"


// FUNCTION: 0x005D5810
Journal* CClientExoApp::GetJournal()
{
    Journal* result = 0;
    if (GetModule() != 0) {
        result = GetModule()->journal;
    }
    return result;
}
