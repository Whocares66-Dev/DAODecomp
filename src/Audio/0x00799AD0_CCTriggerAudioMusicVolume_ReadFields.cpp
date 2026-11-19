class CResGFF {
public:
    int ReadFieldINT(void* structRef, const char* label, int* success, int defaultValue);
};

class CCTrigger {
public:
    int ReadFields(void* gff, void* gffStruct, int mode);
};

class CCTriggerAudioMusicVolume : public CCTrigger {
public:
    int pad0[0x510 / 4];
    int unk510;
    int unk514;
    float unk518;
    float unk51C;
    int ReadFields(void* gff, void* gffStruct, int mode);
};

// FUNCTION: 0x00799AD0
int CCTriggerAudioMusicVolume::ReadFields(void* gff, void* gffStruct, int mode)
{
    void* structHandle = gffStruct;
    unk510 = ((CResGFF*)gff)->ReadFieldINT(structHandle, "EnterState", (int*)&gffStruct, 0);
    unk514 = ((CResGFF*)gff)->ReadFieldINT(structHandle, "ExitState", (int*)&gffStruct, 0);
    unk518 = (float)((CResGFF*)gff)->ReadFieldINT(structHandle, "EnterStateDelay", (int*)&gffStruct, 0) * 0.0010000000474974513;
    unk51C = (float)((CResGFF*)gff)->ReadFieldINT(structHandle, "ExitStateDelay", (int*)&gffStruct, 0) * 0.0010000000474974513;
    if (gffStruct != 0) {
        if (CCTrigger::ReadFields(gff, structHandle, mode) != 0) {
            return 1;
        }
    }
    return 0;
}
