#ifndef WIN32
#define WIN32
#endif
#pragma include_alias("NxMat34.h", "C:/toolchains/physx281/PFiles/NVIDIA Corporation/NVIDIA PhysX SDK/v2.8.1/SDKs/Foundation/include/NxMat34.h")
#define NX_DISABLE_FLUIDS
#pragma push_macro("min")
#pragma push_macro("max")
#undef min
#undef max
#include <NxPhysics.h>
#pragma pop_macro("max")
#pragma pop_macro("min")
#include <float.h>
#include <math.h>
#include <string.h>
#include "Physics/PhysicsScene.h"
#include "Physics/UserDataEncoder.h"
#pragma include_alias("NXU_schema.h", "C:/toolchains/physx281/PFiles/NVIDIA Corporation/NVIDIA PhysX SDK/v2.8.1/Tools/NxuStream2/NXU_schema.h")
#include "NXU_schema.h"
#include "Physics/PhysicsAllocator.h"
#include "Physics/PhysicsActor.h"
#include "Pathfinding/Grid.h"
#include "ECBase/ECDynArray.h"
#include "Math/Vector4f.h"

template<> inline __declspec(noinline) void std::vector<unsigned int>::push_back(const unsigned int& _Val)
{
    if (size() < capacity())
        _Mylast = _Ufill(_Mylast, 1, _Val);
    else
        insert(end(), _Val);
}

template<> inline __declspec(noinline) void std::vector<NxShapeDesc*>::_Tidy()
{
    if (_Myfirst != 0) {
        _Destroy(_Myfirst, _Mylast);
        this->_Alval.deallocate(_Myfirst, _Myend - _Myfirst);
    }
    _Myfirst = 0, _Mylast = 0, _Myend = 0;
}

template<> inline ECBase::ECDynArray<NxShapeDesc*>::~ECDynArray() {}

namespace Physics {
PhysicsActor* __cdecl GetActorOwner(NxActor* actor);
int __cdecl GetActorSoundMaterial(NxActor* actor);
void __cdecl SetActorSoundMaterial(NxActor* actor, int soundMaterial);
}

static __forceinline void AssignVec3(Math::Vector4f& dst, const NxVec3& src)
{
    dst.x = src.x;
    dst.y = src.y;
    dst.z = src.z;
}

static __forceinline Physics::ActorUserRecord* ActorRecordsData(ECBase::ECDynArray<Physics::ActorUserRecord>& arr)
{
    if (arr.RawFirst() && arr.Count()) {
        if (!(0 < arr.Count())) _invalid_parameter_noinfo();
        return arr.RawFirst();
    }
    return &ECBase::ECDynArray<Physics::ActorUserRecord>::s_default;
}

static __forceinline Physics::ShapeUserRecord* ShapeRecordsData(ECBase::ECDynArray<Physics::ShapeUserRecord>& arr)
{
    unsigned int n = arr.Count();
    return 0U < n ? arr.RawFirst() : &ECBase::ECDynArray<Physics::ShapeUserRecord>::s_default;
}

// FUNCTION: 0x0082A830
bool Physics::PhysicsScene::SaveStaticPhysics(Pathfinding::Grid* grid, void** out, int* size, bool remove)
{
    if (!grid || (!out && !remove)) return false;
    Math::Vector4f low(0, 0, 0), high(0, 0, 0);
    bool removed = false;
    unsigned count = nxScene->getNbActors();
    nxScene->getActors();
    NXU::NxuPhysicsCollection collection;
    NxBounds3 bounds;
    bounds.min = NxVec3(FLT_MAX, FLT_MAX, FLT_MAX);
    bounds.max = NxVec3(-FLT_MAX, -FLT_MAX, -FLT_MAX);
    UserDataEncoder encoder(count, this);
    for (unsigned i = 0; i < count; ++i) {
        bool found = false;
        NxActor* actor = nxScene->getActors()[i];
        unsigned n = actor->getNbShapes();
        NxShape* const* shapes = actor->getShapes();
        for (unsigned j = 0; j < n; ++j) {
            if (found) break;
            if (((shapes[j]->getGroupsMask().bits0 >> 23) & 1) != 0) {
                found = false;
            } else {
                shapes[j]->getWorldBounds(bounds);
                NxVec3 center, extent;
                center.x = bounds.min.x + bounds.max.x;
                center.y = bounds.min.y + bounds.max.y;
                center.z = bounds.min.z + bounds.max.z;
                center.x *= 0.5;
                center.y *= 0.5;
                center.z *= 0.5;
                bounds.getExtents(extent);
                AssignVec3(low, center - extent);
                AssignVec3(high, center + extent);
                found = grid->HasOpenCellInBox(&low, &high, 15.0f, sqrtf(200.0f));
                removed = !found;
            }
        }
        if (found) {
            NxActorDesc_Template<PhysicsAllocator> desc;
            __declspec(align(16)) ECBase::ECDynArray<NxShapeDesc*> savedShapes;
            actor->saveToDesc(desc);
            n = actor->getNbShapes();
            NxShape* const* shapeList = actor->getShapes();
            for (unsigned k = 0; k < n; ++k) {
                switch (shapeList[k]->getType()) {
                case NX_SHAPE_PLANE: {
                    NxPlaneShapeDesc* d = new NxPlaneShapeDesc;
                    static_cast<NxPlaneShape*>(shapeList[k])->saveToDesc(*d);
                    desc.shapes.pushBack(d);
                    savedShapes.Add(d);
                    break;
                }
                case NX_SHAPE_SPHERE: {
                    NxSphereShapeDesc* d = new NxSphereShapeDesc;
                    static_cast<NxSphereShape*>(shapeList[k])->saveToDesc(*d);
                    desc.shapes.pushBack(d);
                    savedShapes.Add(d);
                    break;
                }
                case NX_SHAPE_BOX: {
                    NxBoxShapeDesc* d = new NxBoxShapeDesc;
                    static_cast<NxBoxShape*>(shapeList[k])->saveToDesc(*d);
                    desc.shapes.pushBack(d);
                    savedShapes.Add(d);
                    break;
                }
                case NX_SHAPE_CAPSULE: {
                    NxCapsuleShapeDesc* d = new NxCapsuleShapeDesc;
                    static_cast<NxCapsuleShape*>(shapeList[k])->saveToDesc(*d);
                    desc.shapes.pushBack(d);
                    savedShapes.Add(d);
                    break;
                }
                case NX_SHAPE_MESH: {
                    NxTriangleMeshShapeDesc* d = new NxTriangleMeshShapeDesc;
                    static_cast<NxTriangleMeshShape*>(shapeList[k])->saveToDesc(*d);
                    desc.shapes.pushBack(d);
                    savedShapes.Add(d);
                    break;
                }
                default:
                    continue;
                }
            }
            desc.group = 5;
            for (unsigned j = 0; j < desc.shapes.size(); ++j) {
                desc.shapes[j]->group = 5;
            }
            NxActor* clone = nxScene->createActor(desc);
            if (clone->userData) {
                SetActorSoundMaterial(clone, GetActorSoundMaterial(clone));
            }
            const char* properties = encoder.EncodeUserProperties(clone);
            NXU::addActor(collection, *clone, properties, 0);
            nxScene->releaseActor(*clone);
            savedShapes.DeleteAll(false);
        } else if (remove && removed) {
            PhysicsActor* owner = GetActorOwner(actor);
            if (owner) owner->ReleaseNxActor(actor);
        }
    }
    if (out) {
        int dataSize = 0;
        void* data = NXU::saveCollectionToMemory(&collection, "Physics", NXU::FT_BINARY, false, false, 0, 0, dataSize);
        unsigned actors = encoder.actorRecordCount;
        unsigned shapes = encoder.shapeRecordCount;
        if ((int)actors > 0) {
            unsigned actorBytes = actors * 16;
            unsigned shapeBytes = shapes * 12;
            *size = dataSize + actorBytes + shapeBytes + 16;
            *out = ::operator new(*size);
            char* dest = (char*)*out;
            *(int*)dest = *size; dest += 4;
            *(unsigned*)dest = dataSize; dest += 4;
            memcpy(dest, data, dataSize); dest += dataSize;
            *(unsigned*)dest = actors; dest += 4;
            memcpy(dest, ActorRecordsData(encoder.actorRecords), actorBytes); dest += actorBytes;
            *(unsigned*)dest = shapes; dest += 4;
            memcpy(dest, ShapeRecordsData(encoder.shapeRecords), shapeBytes);
            NXU::releaseCollectionMemory(data);
            NXU::releasePersistentMemory();
        }
    }
    return true;
}
