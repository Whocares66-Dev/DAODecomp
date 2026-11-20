class GThread {
    int pad0[7];
    volatile int unk1C;
public:
    __forceinline int ReadSuspendCount() const { return unk1C; }
    bool IsSuspended() const;
};

// FUNCTION: 0x00418780
bool GThread::IsSuspended() const
{
    return ReadSuspendCount() > 0;
}
