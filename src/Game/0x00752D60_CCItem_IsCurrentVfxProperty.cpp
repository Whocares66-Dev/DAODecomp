// Candidate for 0x00752D60 CCItem::IsCurrentVfxProperty. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

class CCItem {
public:
    int pad0[0x6D8 / 4];
    int currentVfxPropertyId;
    bool IsCurrentVfxProperty(int propertyId);
};

// FUNCTION: 0x00752D60
bool CCItem::IsCurrentVfxProperty(int propertyId)
{
    return propertyId == currentVfxPropertyId;
}
