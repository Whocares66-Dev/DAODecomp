// Candidate for 0x00697060 CCObject::RemoveFromArea.

namespace SmartData {
class Attribute {
public:
    unsigned int Get();
    int unk0, unk4, unk8, unkC;
};
}

class CCArea {
public:
    void RemoveObjectFromTeam(void* object, int team);
    void RemoveObject(unsigned int id);
};

class CCObject {
public:
    virtual void vf00(); virtual void vf04(); virtual void vf08(); virtual void vf0C();
    virtual void vf10(); virtual void vf14(); virtual void vf18(); virtual void vf1C();
    virtual void vf20(); virtual void vf24(); virtual void vf28(); virtual void vf2C();
    virtual void vf30(); virtual void vf34(); virtual void vf38(); virtual void vf3C();
    virtual void vf40(); virtual void vf44(); virtual void vf48(); virtual void vf4C();
    virtual void vf50(); virtual void vf54(); virtual void vf58(); virtual void vf5C();
    virtual void vf60(); virtual void vf64(); virtual void vf68(); virtual void vf6C();
    virtual void vf70(); virtual void vf74(); virtual void vf78(); virtual void vf7C();
    virtual void vf80(); virtual void vf84(); virtual void vf88(); virtual void vf8C();
    virtual void vf90(); virtual void vf94(); virtual void vf98(); virtual void vf9C();
    virtual void vfA0(); virtual void vfA4(); virtual void vfA8(); virtual void vfAC();
    virtual void vfB0(); virtual void vfB4(); virtual void vfB8(); virtual void vfBC();
    virtual void vfC0(); virtual void vfC4(); virtual void vfC8(); virtual void vfCC();
    virtual void vfD0(); virtual void vfD4(); virtual void vfD8(); virtual void vfDC();
    virtual void vfE0(); virtual void vfE4(); virtual void vfE8(); virtual void vfEC();
    virtual void vfF0(); virtual void vfF4(); virtual void vfF8(); virtual void vfFC();
    virtual void vf100(); virtual void vf104();
    virtual void ResetVisualState();  // slot 66 (+0x108)
    virtual void vf10C(); virtual void vf110(); virtual void vf114(); virtual void vf118();
    virtual void vf11C(); virtual void vf120(); virtual void vf124(); virtual void vf128();
    virtual void vf12C(); virtual void vf130(); virtual void vf134(); virtual void vf138();
    virtual void vf13C(); virtual void vf140(); virtual void vf144(); virtual void vf148();
    virtual void vf14C(); virtual void vf150();
    virtual void UpdateAILevel();  // slot 85 (+0x154)

    CCArea* Area();
    void RemoveFromArea();
    SmartData::Attribute attr;  // +0x4
    int pad0[(0x254 - 0x14) / 4];
    int areaId;  // +0x254
    int pad1[(0x3C4 - 0x258) / 4];
    int teamId;  // +0x3C4
};

// FUNCTION: 0x00697060
void CCObject::RemoveFromArea()
{
    CCArea* area = Area();
    if (area != 0) {
        areaId = -1;
        area->RemoveObjectFromTeam(this, teamId);
        unsigned int id = attr.Get();
        area->RemoveObject(id);
        ResetVisualState();
        UpdateAILevel();
    }
}
