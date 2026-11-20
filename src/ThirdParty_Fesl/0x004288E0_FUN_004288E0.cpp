// Candidate for 0x004288E0 FUN_004288E0. Check: python tools/daocheck.py <this file>

// Stand-in: the class is unknown; the only member used is the counter at +8.
class FeslStandIn {
public:
    char pad0[8];
    unsigned int unk08;
    void FUN_00423400(unsigned int index, unsigned char* value);
    void FUN_004288E0(unsigned char* value);
};

// FUNCTION: 0x004288E0
void FeslStandIn::FUN_004288E0(unsigned char* value)
{
    unsigned int old = this->unk08;
    this->unk08 = old + 1;
    this->FUN_00423400(old, value);
}
