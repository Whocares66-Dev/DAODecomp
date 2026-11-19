class CResGFF {
public:
    unsigned short ReadFieldWORD(unsigned int* structHandle, char* label, int* success, unsigned short defaultValue);
};

class CCTrigger {
public:
    int ReadFields(CResGFF* gff, unsigned int* structHandle, unsigned int flags);
};

class CCTriggerAreaTransition : public CCTrigger {
public:
    int pad0[0x510 / 4];
    unsigned short loadScreenId;
    int ReadFields(void* a1, void* a2, void* a3);
};

// FUNCTION: 0x00799970
int CCTriggerAreaTransition::ReadFields(void* a1, void* a2, void* a3)
{
    CCTrigger::ReadFields((CResGFF*)a1, (unsigned int*)a2, (unsigned int)a3);
    unsigned short v = ((CResGFF*)a1)->ReadFieldWORD((unsigned int*)a2, "LoadScreenID", (int*)&a3, 0);
    this->loadScreenId = v;
    return 1;
}
