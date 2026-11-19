namespace Gff4 {
class BlockRef {
public:
    void SetInt32(unsigned int fieldId, void* value);
};
}

class CCTrigger {
public:
    void SaveToStruct(void* saveStruct);
};

class CCTriggerAreaTransition : public CCTrigger {
public:
    int pad0[0x510 / 4];
    unsigned short loadScreenId;
    void SaveToStruct(void* saveStruct);
};

// FUNCTION: 0x00799F70
void CCTriggerAreaTransition::SaveToStruct(void* saveStruct)
{
    CCTrigger::SaveToStruct(saveStruct);
    unsigned int v = this->loadScreenId;
    ((Gff4::BlockRef*)saveStruct)->SetInt32(0x3eee, &v);
}
