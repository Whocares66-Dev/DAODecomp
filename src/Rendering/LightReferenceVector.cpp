#include "General/SafePointerList.h"
#include "General/SafePointer.h"
#include "ECBase/ECDynArray.h"
#include "Renderer/LightList.h"
#include "Renderer/LightGroup.h"
#include "Renderer/LightSlot.h"
#include "Renderer/ObjectNodeLightReference.h"
#include "Renderer/Renderer.h"
#include "GraphicsStructures/Object.h"
#include "GraphicsStructures/ObjectNodeLight.h"
#include "GraphicsStructures/ObjectNodePointLight.h"
#include "ECBase/ECStaticArray.h"

// The standard-library members SafePointerList.cpp and LightList.cpp calls out of line (declared there without a body).

typedef General::SafePointer<Renderer::ObjectNodeLightReference> LightRef;


// FUNCTION: 0x00463DB0 std::vector<General::SafePointer<Renderer::ObjectNodeLightReference>>::push_back
template __declspec(noinline) void std::vector<LightRef>::push_back(const LightRef &);
