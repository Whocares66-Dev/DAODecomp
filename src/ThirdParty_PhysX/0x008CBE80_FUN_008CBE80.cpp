namespace ECMemory
{
void __cdecl Free(void *);
}
namespace NXU
{
class C_Base
{
  public:
    virtual ~C_Base()
    {
    }
    virtual void vfunction1() = 0;
    C_Base *DeletingDestructor(unsigned char flags);
};
} // namespace NXU

// FUNCTION: 0x008CBE80
NXU::C_Base *NXU::C_Base::DeletingDestructor(unsigned char flags)
{
    this->C_Base::~C_Base();
    if (flags & 1)
    {
        ECMemory::Free(this);
    }
    return this;
}
