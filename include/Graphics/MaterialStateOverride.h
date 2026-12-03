#pragma once
#include "Graphics/DeviceStatePair.h"
#include "ECBase/ECDynArray.h"
#include "Graphics/MaterialPassStateArray.h"
namespace Graphics
{
class MaterialObjectInstance;
class MaterialSemantic;
class MaterialStateOverride
{
  public:
    int mode;
    ECBase::ECDynArray<DeviceStatePair> states;
    void *builtForTechnique;
    MaterialObjectInstance *instance;
    unsigned char dirty;
    unsigned char hasOpacityOverride, pad2, pad3;
    MaterialPassStateArray passBindings;
    float *opacityValue;
    static MaterialPassStateArray::PassBinding s_defaultEntry;
    unsigned char IsIdle();
    void SetInstance(MaterialObjectInstance *owner); // folded setter of +0x18
    void End();
    void ApplyToPass(MaterialPassStateArray::PassBinding *);
    ~MaterialStateOverride();
    void AddState(int, int);
    void SetOpacity(float);
    bool SetMaterialOpacity(int id, float opacity);
    void ClearStates();
    void Reset(int);
    MaterialStateOverride();
    __forceinline unsigned int StatesSize() const
    {
        return (unsigned int)states.size();
    }
    void Rebuild();
    void Apply();
};
} // namespace Graphics
