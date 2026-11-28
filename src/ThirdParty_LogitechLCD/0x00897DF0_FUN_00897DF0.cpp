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
    virtual int *GetAddress_0x4();
    int FUN_00897DF0();
};

// Returns the value at the address supplied by virtual slot 0x20.
// FUNCTION: 0x00897DF0
int CLCDBase::FUN_00897DF0()
{
    return *GetAddress_0x4();
}
