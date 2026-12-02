#include "GraphicsStructures/Object.h"
#include "Graphics/GraphicsDriver.h"
#include "Animation/BlendNode.h"
#include "Animation/ClipContribution.h"
#include "Animation/KeyTrack.h"
#include "GraphicsStructures/ExportValue.h"
#include "Math/Vector4f.h"
#include "Math/Vector3f.h"
#include <math.h>
#include "GraphicsStructures/ObjectNode.h"
#include "Physics/PhysicsObject.h"
#include "GraphicsStructures/RemoteMaterial.h" // verified class header (tools/adopt.py)
#include "GraphicsStructures/ObjectBlueprint.h"
#include "Math/Matrix4x4f.h"
#include <xmmintrin.h>
#include "GraphicsStructures/NodeAttachDependency.h"
#include "GraphicsStructures/ObjectNodeEmitterTarget.h"
#include "GraphicsStructures/TriggerSubObject.h"
#include "GraphicsStructures/Morph.h"
#include "Graphics/ISceneInstance.h"
#include "Graphics/IMemoryFootprint.h"
#include <new>
#include "Math/VectorUA4f.h"
#include "Eclipse/IGraphicsInternal.h"
#include "Math/AABB.h"
#include "Math/Sphere.h"
#include "Math/Vector3.h"
#include "Animation/ModelAnimationTree.h"
#include "ECBase/ECDynArray.h"
#include "ECBase/ECString.h" // verified class header (tools/adopt.py)
#include "Animation/ProceduralController.h"
#include "GraphicsStructures/ObjectNodeEmitter.h"
#include "GraphicsStructures/CrustHookMap.h"
#include "GraphicsStructures/ObjectNodeCrust.h"
#include "Quaternion.h"
#include "GraphicsStructures/Dependency.h"
#include "Graphics/MaterialArtVector4f.h"
#include "Animation/AnimationTask.h"
#include "Animation/AnimationTree.h"
#include <vector>
#include "GraphicsStructures/ObjectNodeBlueprint.h"
#include "Physics/ShapePrototype.h"
#include "Physics/PhysicsScene.h"
#include "Core/ListQueue.h"
#include "D3DDriver/D3DGraphicsDriverManager.h"
#include "dao_vc8_intrin.h"
#include "Graphics/IRenderable.h" // verified class header (tools/adopt.py)
#include "Graphics/IAnimatable.h" // verified class header (tools/adopt.py)
#include "Graphics/IBaseObject.h"
#include "GraphicsStructures/GraphicsStructuresManager.h"
#include "Animation/AnimationManager.h"
#include "GraphicsStructures/ObjectNodeCloth.h"
#include "Graphics/IRenderableNode.h"
#include "GraphicsStructures/ObjectNodeMesh.h"
#include "Graphics/MaterialObjectInstance.h"
#include "Graphics/MaterialObject.h"
#include "Graphics/Material.h"
#include "Umbra/ReferenceCount.h"
#include "GraphicsStructures/LightmapRecord.h"
#include "GraphicsStructures/ObjectNodeEmitterBlueprint.h"
#include "MaterialObjectRef.h"
#include "FacialAnimation/FacialAnimationManager.h"
#include "GraphicsStructures/PhysicsNodeFunctor.h"
#include <wchar.h>
#include <intrin.h>

// The standard-library members Object.cpp and ObjectBlueprint.cpp calls out of line (declared there without a body).

// FUNCTION: 0x00543F80 std::vector<GraphicsStructures::LightmapRecord>::empty
template __declspec(noinline) bool std::vector<GraphicsStructures::LightmapRecord>::empty() const;

// FUNCTION: 0x005484B0 std::list<GraphicsStructures::ObjectNode *>::clear
template __declspec(noinline) void std::list<GraphicsStructures::ObjectNode *>::clear();

template __declspec(noinline) void std::list<GraphicsStructures::Object *>::clear();


// FUNCTION: 0x0054C920 std::vector<GraphicsStructures::ExportValue>::resize
template __declspec(noinline) void std::vector<GraphicsStructures::ExportValue>::resize(std::vector<GraphicsStructures::ExportValue>::size_type);

