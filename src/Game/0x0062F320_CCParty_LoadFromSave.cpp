// Candidate for 0x0062F320 CCParty::LoadFromSave.

namespace Gff4 {
class BlockRef {
public:
    void GetStructField(void* out, unsigned int id);
};
}

class PlotManager {
public:
    void Load(void* saveStruct);
};

class Inventory {
public:
    virtual void vf00(); virtual void vf04(); virtual void vf08(); virtual void vf0C();
    virtual void vf10(); virtual void vf14(); virtual void vf18(); virtual void vf1C();
    virtual void vf20(); virtual void vf24(); virtual void vf28(); virtual void vf2C();
    virtual void vf30(); virtual void vf34(); virtual void vf38(); virtual void vf3C();
    virtual void vf40(); virtual void vf44(); virtual void vf48(); virtual void vf4C();
    virtual void vf50(); virtual void vf54(); virtual void vf58(); virtual void vf5C();
    virtual void vf60(); virtual void vf64(); virtual void vf68(); virtual void vf6C();
    virtual void Load(void* savedParty);
};

class CGameObject {
public:
    virtual void vf00(); virtual void vf04(); virtual void vf08(); virtual void vf0C();
    virtual void vf10(); virtual void vf14(); virtual void vf18(); virtual void vf1C();
    virtual void vf20(); virtual void vf24(); virtual void vf28(); virtual void vf2C();
    virtual void vf30(); virtual void vf34(); virtual void vf38(); virtual void vf3C();
    virtual void vf40(); virtual void vf44(); virtual void vf48(); virtual void vf4C();
    virtual void vf50(); virtual void vf54(); virtual void vf58(); virtual void vf5C();
    virtual void vf60(); virtual void vf64();
};

class CCParty : public CGameObject {
public:
    int pad0[0x208 / 4];
    Inventory* inventory;
    PlotManager* plotManager;
    void EnsurePlotManager();
    void LoadFromSave(void* savedParty);
};

// FUNCTION: 0x0062F320
void CCParty::LoadFromSave(void* savedParty)
{
    int local_c[3];
    if (*(int*)savedParty != 0) {
        ((Gff4::BlockRef*)savedParty)->GetStructField(local_c, 0x4010);
        if (local_c[0] != 0) {
            EnsurePlotManager();
            if (this->plotManager != 0) {
                this->plotManager->Load(local_c);
            }
        }
        if (this->inventory != 0) {
            this->inventory->Load(savedParty);
        }
    }
    this->vf64();
}
