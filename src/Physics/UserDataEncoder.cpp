#include "Physics/UserDataEncoder.h"
#ifndef WIN32
#define WIN32
#endif
#pragma include_alias(                                                                                                 \
    "NxMat34.h",                                                                                                       \
    "C:/toolchains/physx281/PFiles/NVIDIA Corporation/NVIDIA PhysX SDK/v2.8.1/SDKs/Foundation/include/NxMat34.h")
#include <NxPhysics.h>
#include "Physics/PhysicsScene.h"
#include "ECBase/ECString.h"
#include <string.h>
#include <stdlib.h>

template __declspec(noinline) void std::vector<Physics::ActorUserRecord>::resize(size_type);
template __declspec(noinline) void std::vector<Physics::ShapeUserRecord>::resize(size_type);
template <> std::vector<unsigned int>::iterator std::vector<unsigned int>::insert(iterator, const unsigned int &);

// The record arrays use out-of-line destructors that tail-call the vectors'
// cleanup.
template <> void std::vector<Physics::ActorUserRecord>::_Tidy();
template <> void std::vector<Physics::ShapeUserRecord>::_Tidy();
template <> __forceinline std::vector<Physics::ActorUserRecord>::~vector()
{
    _Tidy();
}
template <> __forceinline std::vector<Physics::ShapeUserRecord>::~vector()
{
    _Tidy();
}
template <> inline __declspec(noinline) ECBase::ECDynArray<Physics::ActorUserRecord>::~ECDynArray()
{
}
template <> inline __declspec(noinline) ECBase::ECDynArray<Physics::ShapeUserRecord>::~ECDynArray()
{
}
template <> __declspec(nothrow) ECBase::ECDynArray<unsigned int>::~ECDynArray();
template <> void ECBase::ECDynArray<unsigned int>::RemoveAt(unsigned int index) throw();

// FUNCTION: 0x00826740
Physics::UserDataEncoder::~UserDataEncoder()
{
    while (unk2C.size() != 0)
    {
        unsigned int index = unk2C.size() - 1;
        delete[] reinterpret_cast<char *>(*unk2C.GetOrDefault(index));
        unk2C.RemoveAt(unk2C.size() - 1);
    }
    if (properties != 0)
    {
        ::operator delete(properties);
        properties = 0;
    }
}

// Emitted by VC8 with the vftable.
// FUNCTION: 0x00827030 Physics::UserDataEncoder::`scalar deleting destructor'
// The base's inline virtual, emitted with its vftable.
// FUNCTION: 0x00821570 NXU_userNotify::NXU_preNotifySceneInstance

// FUNCTION: 0x0082A2B0
Physics::UserDataEncoder::UserDataEncoder(int count, PhysicsScene *scene) : actorRecords(0), shapeRecords(0), unk2C(0)
{
    actorRecordCount = 0;
    shapeRecordCount = 0;
    properties = 0;
    propertiesCapacity = 0;
    this->scene = scene;
    actorRecords.resize(count);
    shapeRecords.resize(count * 2);
    unk2C.ReserveIfAboveSize(count * 2);
}

static __forceinline Physics::ActorUserRecord &AtActor(ECBase::ECDynArray<Physics::ActorUserRecord> &arr,
                                                       unsigned int index)
{
    return index < arr.size() ? arr.ElementAt(index) : ECBase::ECDynArray<Physics::ActorUserRecord>::s_default;
}

static __forceinline Physics::ShapeUserRecord &AtShape(ECBase::ECDynArray<Physics::ShapeUserRecord> &arr,
                                                       unsigned int index)
{
    return index < arr.size() ? arr.ElementAt(index) : ECBase::ECDynArray<Physics::ShapeUserRecord>::s_default;
}

static __forceinline void AppendValue(ECBase::ECDynArray<unsigned int> &buffers, unsigned int value,
                                      const unsigned int &entry)
{
    // The in-place append uses the buffer value already held by the caller.
    if (buffers.size() < buffers.capacity())
    {
        unsigned int *last = buffers.RawLast();
        *last = value;
        buffers.RawLastRef() = last + 1;
    }
    else
    {
        buffers.insert(buffers.end(), entry);
    }
}

static __forceinline void AppendEncoded(Physics::UserDataEncoder *self, const unsigned int &entry,
                                        const ECBase::ECString &text)
{
    char *buffer = reinterpret_cast<char *>(entry);
    strcpy(buffer, text.ToNarrow().c_str());
    AppendValue(self->unk2C, reinterpret_cast<unsigned int>(buffer), entry);
}

#pragma strict_gs_check(on)
// FUNCTION: 0x0082A370
const char *Physics::UserDataEncoder::EncodeUserProperties(NxActor *actor)
{
    ECBase::ECString text;
    ECBase::ECString part;
    if (!actor->userData)
    {
        text.append(L"-1");
    }
    else
    {
        if (actorRecords.size() <= actorRecordCount)
            actorRecords.resize(actorRecords.size() + 32);
        AtActor(actorRecords, actorRecordCount) = *static_cast<ActorUserRecord *>(actor->userData);
        AtActor(actorRecords, actorRecordCount).ResetObjectAndOwner();
        ECBase::ECString::Format(&part, L"%d", actorRecordCount);
        text.append(part);
        ++actorRecordCount;
    }

    unsigned int count = actor->getNbShapes();
    NxShape *const *shapeList = actor->getShapes();
    for (unsigned int i = 0; i < count; ++i)
    {
        if (!shapeList[i]->userData)
        {
            text.append(L",-1");
        }
        else
        {
            if (shapeRecords.size() <= shapeRecordCount)
                shapeRecords.resize(shapeRecords.size() + 32);
            AtShape(shapeRecords, shapeRecordCount) = *static_cast<ShapeUserRecord *>(shapeList[i]->userData);
            AtShape(shapeRecords, shapeRecordCount).ResetOwner();
            ECBase::ECString::Format(&part, L",%d", shapeRecordCount);
            text.append(part);
            ++shapeRecordCount;
        }
    }
    char *result = new char[text.size() + 1];
    AppendEncoded(this, reinterpret_cast<unsigned int>(result), text);
    return result;
}
#pragma strict_gs_check(off)

// FUNCTION: 0x0082A6F0
void Physics::UserDataEncoder::NXU_notifyActor(NxActor *actor, const char *userProperties)
{
    if (scene != 0)
    {
        int len = strlen(userProperties);
        if (propertiesCapacity < len)
        {
            ::operator delete(properties);
            properties = (char *)::operator new(len + 1);
            propertiesCapacity = len;
        }
        char *dst = properties;
        const char *src = userProperties;
        char c;
        do
        {
            c = *src;
            *dst = c;
            src++;
            dst++;
        } while (c != 0);
        scene->RecordLoadedActor(actor);
        char *context = 0;
        char *token = strtok_s(properties, ",", &context);
        int id = atoi(token);
        ShapeUserRecord *shapeRecords = scene->shapeUserRecords;
        if (id != -1)
        {
            actor->userData = &scene->actorUserRecords[actorRecordCount];
            actorRecordCount++;
        }
        unsigned int count = actor->getNbShapes();
        NxShape *const *shapes = actor->getShapes();
        unsigned int i = 0;
        if (count > 0)
        {
            do
            {
                char *shapeToken = strtok_s(0, ",", &context);
                int shapeId = atoi(shapeToken);
                if (shapeId != -1)
                {
                    shapes[i]->userData = &shapeRecords[shapeRecordCount];
                    shapeRecordCount++;
                    shapes[i]->setGroup(5);
                }
                i++;
            } while (i < count);
        }
    }
}

// FUNCTION: 0x0082A810
void Physics::UserDataEncoder::NXU_notifyTriangleMesh(NxTriangleMesh *mesh, const char *)
{
    if (scene != 0)
    {
        scene->RecordLoadedTriangleMesh(mesh);
    }
}
