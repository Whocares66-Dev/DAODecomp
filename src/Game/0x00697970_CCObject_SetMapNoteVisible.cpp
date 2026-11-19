// Candidate for 0x00697970 CCObject::SetMapNoteVisible.

class SmartBoolAttribute {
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
    unsigned char* GetAddress_0xC();
};

class CCObject {
public:
    int pad0[0x97];
    SmartBoolAttribute mapNoteVisibleAttribute;
    void SetMapNoteVisible(unsigned char visible);
};

// FUNCTION: 0x00697970
void CCObject::SetMapNoteVisible(unsigned char visible)
{
    unsigned char* p = mapNoteVisibleAttribute.GetAddress_0xC();
    *p = visible;
    mapNoteVisibleAttribute.vf24();
}
