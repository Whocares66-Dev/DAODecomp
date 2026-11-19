// Candidate for 0x00638560 CCParty::RestoreSelection.

class CCParty {
public:
    int pad0[0x208 / 4];
    unsigned int controlledIdAcrossLoad;
    unsigned char SetSelection(unsigned int id, unsigned char click, int arg);
    void RestoreSelection();
};

// FUNCTION: 0x00638560
void CCParty::RestoreSelection()
{
    if (this->controlledIdAcrossLoad != 0xffffffff) {
        this->SetSelection(this->controlledIdAcrossLoad, 0, 1);
    }
}
