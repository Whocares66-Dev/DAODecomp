struct LCDAddress
{
    int unk0;
    int unk4;
};
class CLCDBase
{
  public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual LCDAddress *GetAddress_0x4();
    int FUN_00897E00();
};
// Returns the second word of the address supplied by the virtual method.
// FUNCTION: 0x00897E00
int CLCDBase::FUN_00897E00()
{
    return GetAddress_0x4()->unk4;
}
