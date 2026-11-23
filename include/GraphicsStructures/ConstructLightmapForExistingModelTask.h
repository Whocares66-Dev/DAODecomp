#pragma once
// The recovered base header supplies layout-only standard-library types.
// Keep those declarations separate from the SDK's real standard library.
#pragma push_macro("std")
#undef std
#define std ConstructObjectTaskLayoutTypes
#include "GraphicsStructures/ConstructObjectTask.h"
#pragma pop_macro("std")
namespace GraphicsStructures {
class ConstructLightmapForExistingModelTask : public ConstructObjectTask {
public:
    void* GetParams() const { return *(void* const*)&unk18; }
    void SetParams(void* value) { *(void**)&unk18 = value; }
    __declspec(property(get=GetParams, put=SetParams)) void* params;
    ConstructLightmapForExistingModelTask(void* existingObject, void* event, void* params, int word, int pool);
    virtual ~ConstructLightmapForExistingModelTask() {}
    virtual int Execute(float timeout);
};
}

