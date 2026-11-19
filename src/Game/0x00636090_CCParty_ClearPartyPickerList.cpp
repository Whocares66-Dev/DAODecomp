namespace ECBase {
template <class T>
class ECDynArray {
public:
    void DestroyAll(char freeStorage);
};
}

class PartyPickerEntry;

class PartyPickerAttr {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    ECBase::ECDynArray<PartyPickerEntry*>* GetAddress_0xC();
};

class CCParty {
public:
    char pad0[0x270];
    PartyPickerAttr partyPickerList;
    void ClearPartyPickerList();
};

// FUNCTION: 0x00636090
void CCParty::ClearPartyPickerList()
{
    this->partyPickerList.GetAddress_0xC()->DestroyAll(0);
    this->partyPickerList.vf24();
}
