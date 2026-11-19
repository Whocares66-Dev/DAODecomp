// Candidate for 0x00639DB0 CCParty::Deselect.

struct IdVec {
    int unk0;
    unsigned int* first;
    unsigned int* last;
    int unk1;
    bool VectorContains(unsigned int* value);
    void VectorRemoveValue(void* value);
};

struct CreatureAttr {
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
    int pad[6];
    IdVec* GetAddress_0xC();
};

class CCParty {
public:
    int pad0[0x184 / 4];
    IdVec selectedIds;
    CreatureAttr selectedCreatures;
    bool CycleSelection(int step);
    bool Deselect(unsigned int id);
};

class CClientExoApp {
public:
    void* GetCreatureById(unsigned int id);
};

extern CClientExoApp* g_clientExoApp;

// FUNCTION: 0x00639DB0
bool CCParty::Deselect(unsigned int id)
{
    bool result = false;
    IdVec* ids = &this->selectedIds;
    if (ids->VectorContains(&id)) {
        void* creature = g_clientExoApp->GetCreatureById(id);
        if (creature != 0) {
            int n = 0;
            if (ids->first != 0) {
                n = ((int)ids->last - (int)ids->first) >> 2;
            }
            if ((unsigned int)n <= 1) {
                this->CycleSelection(1);
            } else {
                ids->VectorRemoveValue(&id);
                this->selectedCreatures.GetAddress_0xC()->VectorRemoveValue(&creature);
                this->selectedCreatures.vf24();
            }
            result = true;
        }
    }
    return result;
}
