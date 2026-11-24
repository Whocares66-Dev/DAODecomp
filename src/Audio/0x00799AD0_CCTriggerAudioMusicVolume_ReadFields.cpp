#include "CCTriggerAudioMusicVolume.h"
class CResGFF {
public:
    int ReadFieldINT(void* structRef, const char* label, int* success, int defaultValue);
};



// FUNCTION: 0x00799AD0
int CCTriggerAudioMusicVolume::ReadFields(CResGFF* gff, unsigned int* gffStruct, unsigned int mode)
{
    void* structHandle = gffStruct;
    unk510 = ((CResGFF*)gff)->ReadFieldINT(structHandle, "EnterState", (int*)&gffStruct, 0);
    unk514 = ((CResGFF*)gff)->ReadFieldINT(structHandle, "ExitState", (int*)&gffStruct, 0);
    unk518 = (float)((CResGFF*)gff)->ReadFieldINT(structHandle, "EnterStateDelay", (int*)&gffStruct, 0) * 0.0010000000474974513;
    unk51C = (float)((CResGFF*)gff)->ReadFieldINT(structHandle, "ExitStateDelay", (int*)&gffStruct, 0) * 0.0010000000474974513;
    if (gffStruct != 0) {
        if (CCTrigger::ReadFields(gff, (unsigned int*)structHandle, mode) != 0) {
            return 1;
        }
    }
    return 0;
}
