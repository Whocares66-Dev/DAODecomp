#pragma once

class CCObject;
namespace EC { class ModelPlacement; }
namespace Gff4 { class StructReader; }
namespace Math { class CollisionOutputParameter; class Vector4f; }
namespace Physics { class IPhysicsScene; }

namespace World {
class HitResult;

Physics::IPhysicsScene* CurrentScene();  // 0x00648B30
void __stdcall ClassifyHit(HitResult* out, Math::CollisionOutputParameter* hit);  // 0x00648B70
void __stdcall CollectRayHits(void* hits, const float* from, const float* to, unsigned int mask, bool flag);  // 0x00648BD0
void __stdcall OverlapSphere(void* hits, const float* center, float radius, unsigned int mask);  // 0x00648C00
int __cdecl CompareHitsByCameraDistance(const Math::Vector4f* a, const Math::Vector4f* b);  // 0x0070B1A0
float __cdecl DistanceToCamera(CCObject* object, ...);  // 0x007C4E20
int __cdecl ObjectScreenX(CCObject* object);  // 0x007C4EB0
void __stdcall ReadScatterObject(Gff4::StructReader* reader, EC::ModelPlacement* placement);  // 0x00A288E0
}
