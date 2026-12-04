#pragma once

class NxForceFieldShapeDesc
{
  public:
    virtual ~NxForceFieldShapeDesc()
    {
    }
    virtual void setToDefault();
    virtual bool isValid() const;
};

class NxConvexForceFieldShapeDesc : public NxForceFieldShapeDesc
{
  public:
    virtual /*?*/ void setToDefault(
        /* signature not read: see the disassembly */); /* override slot 1, not
                                                           yet matched */
    virtual bool isValid() const;                       // override slot 2, matched, 0x008A4B30
    char pad0[0x40 - sizeof(NxForceFieldShapeDesc)];
    int meshData;
};
