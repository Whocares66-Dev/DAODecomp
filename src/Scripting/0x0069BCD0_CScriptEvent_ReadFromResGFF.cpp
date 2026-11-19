class CResGFF {
public:
    unsigned int ReadFieldDWORD(void* structRef, const char* label, int* success, unsigned int defaultValue);
    int ReadFieldINT(unsigned int structHandle, const char* label, int* success, int defaultValue);
};

class CDataArrays {
public:
    void ReadFromSave(void* resGff, unsigned int parentStruct, void* blockRef);
};

class CScriptEvent {
public:
    int pad0[8];
    int type;
    unsigned creator;
    unsigned target;

    int ReadFromResGFF(void* resGff, unsigned int structId);
};

// FUNCTION: 0x0069BCD0
int CScriptEvent::ReadFromResGFF(void* resGff, unsigned int structId)
{
    CResGFF* r = (CResGFF*)resGff;
    unsigned int local[3];
    int ok;
    type = r->ReadFieldINT(structId, "EventType", &ok, 0);
    creator = r->ReadFieldDWORD((void*)structId, "Creator", &ok, 0xffffffff);
    target = r->ReadFieldDWORD((void*)structId, "Target", &ok, 0xffffffff);
    local[0] = 0;
    local[1] = 0;
    local[2] = 0;
    ((CDataArrays*)this)->ReadFromSave(resGff, structId, local);
    return 1;
}
