class NxForceFieldShapeDesc { public: virtual ~NxForceFieldShapeDesc(); virtual void setToDefault(); virtual bool isValid() const; };
class NxConvexForceFieldShapeDesc : public NxForceFieldShapeDesc { public: char pad0[0x40 - sizeof(NxForceFieldShapeDesc)]; int meshData; virtual void setToDefault(); virtual bool isValid() const; };
// FUNCTION: 0x008A4B30
bool NxConvexForceFieldShapeDesc::isValid() const
{
    if (meshData) return true;
    return false;
}
