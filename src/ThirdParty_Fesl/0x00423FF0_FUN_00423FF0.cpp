// Candidate for 0x00418760 ?GetExitFlag@GThread@@QBE_NXZ. Check: python tools/daocheck.py <this file>

class GThread
{
public:
    char pad0[0x2];
    unsigned int unk18;

    bool GetExitFlag() const;
};

// FUNCTION: 0x00423FF0
bool GThread::GetExitFlag() const
{
    return ((this->unk18 >> 2) & 1) != 0;
}
