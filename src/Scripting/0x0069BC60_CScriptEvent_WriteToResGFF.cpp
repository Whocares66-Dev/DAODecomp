class CResGFF {
public:
    int WriteFieldDWORD(void* structRef, unsigned int value, const char* label);
    int WriteFieldINT(void* structRef, int value, const char* label);
};

class CDataArrays {
public:
    void WriteToSave(void* resGff, unsigned int parentStruct, void* blockRef);
};

class CScriptEvent {
public:
    int pad0[8];
    int type;
    unsigned creator;
    unsigned target;

    int WriteToResGFF(void* resGff, unsigned int structId);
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
