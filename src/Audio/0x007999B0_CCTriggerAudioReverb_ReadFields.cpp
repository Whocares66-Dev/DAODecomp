#include "ECBase/ECString.h"
#include "CCTriggerAudioReverb.h"
// Candidate for 0x007999B0 CCTriggerAudioReverb::ReadFields.



class CResGFF {
public:
    ECBase::ECString ReadFieldCExoString(void* structRef, const char* label, int* success, const ECBase::ECString& def);
    int ReadFieldINT(void* structRef, const char* label, int* success, int defaultValue);
};



// FUNCTION: 0x007999B0
int CCTriggerAudioReverb::ReadFields(CResGFF* gff, unsigned int* gffStruct, unsigned int mode)
{
    int success;
    {
        this->reverbString = ((CResGFF*)gff)->ReadFieldCExoString(gffStruct, "ReverbPreset", &success, L"");
    }
    this->priority = ((CResGFF*)gff)->ReadFieldINT(gffStruct, "Priority", &success, 0);
    return CCTrigger::ReadFields(gff, gffStruct, mode);
}
