void __cdecl ECMemory_Free(void *);

class NxJointDesc
{
  public:
    virtual ~NxJointDesc()
    {
    }
    NxJointDesc *DeletingDestructor(unsigned char flags);
};

// FUNCTION: 0x00833670
NxJointDesc *NxJointDesc::DeletingDestructor(unsigned char flags)
{
    this->NxJointDesc::~NxJointDesc();
    if (flags & 1)
    {
        ECMemory_Free(this);
    }
    return this;
}
