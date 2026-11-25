#include "CScriptEvent.h"
class CResGFF {
public:
    int WriteFieldDWORD(void* structRef, unsigned int value, const char* label);
    int WriteFieldINT(void* structRef, int value, const char* label);
};





// FUNCTION: 0x0069BC60
int CScriptEvent::WriteToResGFF(void* resGff, unsigned int structId)
{
    CResGFF* r = (CResGFF*)resGff;
    r->WriteFieldINT((void*)structId, type, "EventType");
    r->WriteFieldDWORD((void*)structId, creator, "Creator");
    r->WriteFieldDWORD((void*)structId, target, "Target");
    unsigned int local[3] = {0, 0, 0};
    ((CDataArrays*)this)->WriteToSave(resGff, structId, local);
    return 1;
}
