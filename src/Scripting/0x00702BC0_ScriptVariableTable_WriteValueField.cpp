namespace Gff4 {
class BlockRef {
public:
    void SetInt32(unsigned int fieldId, void* value);
    void SetUInt32(unsigned int fieldId, void* value);
    void SetFloat(unsigned int fieldId, float* value);
    void SetStringById(unsigned int id, void* value);
};
}

class ScriptVariableTable {
public:
    static void __stdcall WriteValueField(void* volatile record, void* saveStruct);
};

// FUNCTION: 0x00702BC0
void __stdcall ScriptVariableTable::WriteValueField(void* volatile record, void* saveStruct)
{
    unsigned char* __restrict rec = (unsigned char*)record;
    switch (rec[8]) {
    case 1: {
        record = *(void**)(rec + 0xc);
        ((Gff4::BlockRef*)saveStruct)->SetInt32(0x426b, (void*)&record);
        return;
    }
    case 2:
        ((Gff4::BlockRef*)saveStruct)->SetFloat(0x426b, (float*)(rec + 0xc));
        return;
    case 4: {
        Gff4::BlockRef* save = (Gff4::BlockRef*)(void* volatile&)saveStruct;
        record = *(void**)(rec + 0xc);
        save->SetUInt32(0x426b, (void*)&record);
        return;
    }
    case 3:
    case 12:
        ((Gff4::BlockRef*)saveStruct)->SetStringById(0x426b, *(void**)(rec + 0xc));
        return;
    }
}
