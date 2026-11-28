// Candidate for 0x005BE210 FMODFileHandle::FMODFileHandle.

namespace Multithreading
{
class Semaphore
{
  public:
    Semaphore(int initial, int maximum);
    ~Semaphore();
};
} // namespace Multithreading

class Stub
{
  public:
    Stub();
    ~Stub();
};

class FMODFileHandle
{
  public:
    FMODFileHandle();
    int unk0;
    Stub unk4;
    char pad5[0xb];
    Multithreading::Semaphore sem10;
};

// FUNCTION: 0x005BE210
FMODFileHandle::FMODFileHandle() : sem10(1, 1)
{
}
