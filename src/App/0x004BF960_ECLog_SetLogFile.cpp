#include "ECLog.h"
#include "ECBase/ECString.h"



// FUNCTION: 0x004BF960
void ECLog::SetLogFile(const ECBase::ECString* name, unsigned char mode, unsigned int codePage)
{
    ECBase::ECString* n = (ECBase::ECString*)name;
    if ((unsigned int)n->size() > 0 && mode > 0) {
        this->mode = mode;
        this->unk44 = 0;
        if (codePage > 0) {
            this->entryLimit = codePage;
        }
        logName.operator=(*n);
        OpenLogFile();
    }
}
