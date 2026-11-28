namespace ECMemory
{
}

class CSpeedTreeRT
{
  public:
    void DeleteBranchGeometry();
    void DeleteFrondGeometry();
    void DeleteLeafGeometry();
};

namespace GraphicsStructures
{

class SpeedTreeModel
{
  public:
    int pad0[0x1bc / 4];
    unsigned int flags;
    int pad1[(0xabc - 0x1c0) / 4];
    int *field_0xABC;
    int *field_0xAC0;
    int *lodCounts;
    void ReleaseGeometry(unsigned int kind);
};

// FUNCTION: 0x0052C4C0
void SpeedTreeModel::ReleaseGeometry(unsigned int kind)
{
    unsigned int *p;
    switch (kind)
    {
    case 1:
        ((CSpeedTreeRT *)this)->DeleteBranchGeometry();
        break;
    case 2:
        ((CSpeedTreeRT *)this)->DeleteFrondGeometry();
        break;
    case 4:
        flags = flags | 0x10000;
        break;
    case 8:
        flags = flags | 0x20000;
        break;
    }
    if ((flags & 0x30000) == 0x30000)
    {
        ((CSpeedTreeRT *)this)->DeleteLeafGeometry();
        if (field_0xABC != 0)
        {
            ::operator delete(field_0xABC);
            field_0xABC = 0;
        }
        if (field_0xAC0 != 0)
        {
            ::operator delete(field_0xAC0);
            field_0xAC0 = 0;
        }
        if (lodCounts != 0)
        {
            ::operator delete(lodCounts);
            lodCounts = 0;
        }
        p = &flags;
        *p = *p & 0xfdfcffff;
        return;
    }
    p = &flags;
    *p = *p & 0xfdffffff;
    return;
}

} // namespace GraphicsStructures
