// Candidate for 0x00635B40 CCParty::RebuildSelectedCreatures. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

class CCParty {
public:
    void FillSelectedCreatures(void* attr, void* ids, unsigned char flag);
    int pad0[0x184 / 4];
    int selectedIds[0x10 / 4];
    int selectedCreatures[0x1C / 4];
    void RebuildSelectedCreatures();
};

// FUNCTION: 0x00635B40
void CCParty::RebuildSelectedCreatures()
{
    void* attr = &this->selectedCreatures;
    void* ids = &this->selectedIds;
    this->FillSelectedCreatures(attr, ids, 0);
}
