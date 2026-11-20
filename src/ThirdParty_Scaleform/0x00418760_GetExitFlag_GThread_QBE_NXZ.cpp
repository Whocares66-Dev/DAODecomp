// Candidate for 0x00418760 ?GetExitFlag@GThread@@QBE_NXZ. Check: python tools/daocheck.py <this file>

class GThread
{
public:
    char pad0[0x18];
    unsigned int unk18;

    bool GetExitFlag() const;
};

// FUNCTION: 0x00418760
bool GThread::GetExitFlag() const
{
    return ((this->unk18 >> 4) & 1) != 0;
}
