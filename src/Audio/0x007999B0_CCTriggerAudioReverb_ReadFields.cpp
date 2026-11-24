#include "ECBase/ECString.h"
// Candidate for 0x007999B0 CCTriggerAudioReverb::ReadFields.



class CResGFF {
public:
    ECBase::ECString ReadFieldCExoString(void* structRef, const char* label, int* success, const ECBase::ECString& def);
    int ReadFieldINT(void* structRef, const char* label, int* success, int defaultValue);
};

class CCTrigger {
public:
    int ReadFields(void* gff, void* gffStruct, int mode);
};

class CCTriggerAudioReverb : public CCTrigger {
public:
    int pad0[0x510 / 4];
    ECBase::ECString reverbString;
    int priority;
    int ReadFields(void* gff, void* gffStruct, int mode);
};

// FUNCTION: 0x007999B0
int CCTriggerAudioReverb::ReadFields(void* gff, void* gffStruct, int mode)
{
    int success;
    {
        this->reverbString = ((CResGFF*)gff)->ReadFieldCExoString(gffStruct, "ReverbPreset", &success, L"");
    }
    this->priority = ((CResGFF*)gff)->ReadFieldINT(gffStruct, "Priority", &success, 0);
    return CCTrigger::ReadFields(gff, gffStruct, mode);
}
