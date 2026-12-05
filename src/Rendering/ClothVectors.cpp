#include "PCH/GraphicsPCH.h"
#include "GraphicsStructures/ClothAttachment.h"
#include "GraphicsStructures/ObjectNodeEmitterBlueprint.h"
#include <vector>

// The standard-library members ClothDescription.cpp and ModelHierarchyReader.cpp calls out of line (declared there
// without a body).

// FUNCTION: 0x0058D420 std::vector<GraphicsStructures::ClothAttachment>::_Tidy
template __declspec(noinline) std::vector<GraphicsStructures::ClothAttachment>::~vector();

// FUNCTION: 0x0058E0D0 std::vector<GraphicsStructures::EmitterPhysicsBindRule>::push_back
template __declspec(noinline) void std::vector<GraphicsStructures::EmitterPhysicsBindRule>::push_back(
    const GraphicsStructures::EmitterPhysicsBindRule &);

// FUNCTION: 0x0058E170 std::vector<GraphicsStructures::ClothAttachment>::push_back
template __declspec(noinline) void std::vector<GraphicsStructures::ClothAttachment>::push_back(
    const GraphicsStructures::ClothAttachment &);
