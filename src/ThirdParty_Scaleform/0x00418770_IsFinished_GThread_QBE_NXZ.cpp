// Candidate for 0x00418770 ?IsFinished@GThread@@QBE_NXZ. Check: python tools/daocheck.py <this file>

class GThread
{
public:
    bool IsFinished() const;
    int pad0[6];
    unsigned int flags;
};

// FUNCTION: 0x00418770
bool GThread::IsFinished() const
{
    return (flags >> 1) & 1;
}
