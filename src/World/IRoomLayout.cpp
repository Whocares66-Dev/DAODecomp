#include "IRoomLayout.h"
#include "FreeLODMemoryTask.h"
#include "IAreaLayout.h"
#include "Multithreading/ThreadManager.h"
#include "Renderer/FrameBufferEffects.h"
#include "TreeInstance.h"
#include "TreeInstanceArray.h"
#include <string.h>

// FUNCTION: 0x00423E70
void* IRoomLayout::GetName()
{
    return (void*)(&unk50);
}

// FUNCTION: 0x005CE2F0
float IRoomLayout::GetFogMaxDistance()
{
    return fogMaxDistance;
}

// FUNCTION: 0x005CE300
float IRoomLayout::GetFogMinDistance()
{
    return fogMinDistance;
}

// FUNCTION: 0x005CE310
float IRoomLayout::GetFogMaxIntensity()
{
    return fogMaxIntensity;
}

// FUNCTION: 0x005CE320
void IRoomLayout::SetFogMaxDistance(float value)
{
    fogMaxDistance = value;
}

// FUNCTION: 0x005CE330
void IRoomLayout::SetFogMinDistance(float value)
{
    fogMinDistance = value;
}

// FUNCTION: 0x005CE340
void IRoomLayout::SetFogMaxIntensity(float value)
{
    fogMaxIntensity = value;
}

// FUNCTION: 0x005CE350
GraphicsStructures::SpeedTreeForest* IRoomLayout::GetCollisionTreeForest()
{
    return (GraphicsStructures::SpeedTreeForest*)(forest104);
}

// FUNCTION: 0x005CE360
GraphicsStructures::SpeedTreeForest* IRoomLayout::GetPlainTreeForest()
{
    return (GraphicsStructures::SpeedTreeForest*)(forest108);
}

inline FreeLODMemoryTask::FreeLODMemoryTask(unsigned int a, unsigned int b)
    : Multithreading::Task(7)
{
    poolA = reinterpret_cast<void*>(b);
    poolB = reinterpret_cast<void*>(a);
}

// FUNCTION: 0x005D2230
void IRoomLayout::QueueFreeLevelMemory(int level)
{
    unsigned int b = poolIds[level];
    unsigned int a = poolIds[level + 2];
    Multithreading::ThreadManager::Get()->QueueTask(new FreeLODMemoryTask(a, b), 0);
    poolIds[level] = -1;
    poolIds[level + 2] = -1;
}

// FUNCTION: 0x005D33B0
int IRoomLayout::GetState()
{
    return requestedState;
}

// FUNCTION: 0x005D33C0
bool IRoomLayout::IsLoadPending()
{
    return loadState == 0;
}

// FUNCTION: 0x00A28550
void IRoomLayout::EnsureFrameBufferEffects()
{
    if (frameBufferEffects == 0) {
        frameBufferEffects = new Renderer::FrameBufferEffects(3);
    }
}

// FUNCTION: 0x00A285C0
ECBase::ECDynArray<GraphicsStructures::Object*>* IRoomLayout::GetSceneObjectVector()
{
    return (ECBase::ECDynArray<GraphicsStructures::Object*>*)(&sceneObjects);
}

// FUNCTION: 0x00A287A0
TreeInstanceArray::TreeInstanceArray(unsigned int n)
{
    data = 0;
    count = n;
    if (n > 0) {
        data = new TreeInstance[n];
    }
}

// FUNCTION: 0x00A28840
void TreeInstanceArray::Clear()
{
    if (data) {
        delete[] data;
    }
    data = 0;
    count = 0;
}

// FUNCTION: 0x00A28880
void* IRoomLayout::GetSceneObject(unsigned int index)
{
    GraphicsStructures::Object* result = 0;
    if (index < GetSceneObjectCount()) result = sceneObjects[index];
    return (void*)(result);
}

// FUNCTION: 0x00A28B30
unsigned int IRoomLayout::GetSceneObjectCount()
{
    return sceneObjects.InlineSize();
}

// FUNCTION: 0x00A28FC0
void IRoomLayout::BuildVisibilityMasks(IAreaLayout* layout)
{
    if (layout != 0) {
        unsigned int count = visibilityList.InlineSize();
        unsigned int* ids = visibilityList.Begin();
        RoomMask* rb = &masks;
        rb->SetOwn(GetIndex());
        unsigned int i = 0;
        if (count > 0) {
            do {
                IRoomLayout* room = static_cast<IRoomLayout*>(layout->GetRoomById(ids[i]));
                if (room != 0) {
                    Bits4 bits = rb->FromIndex(room->GetIndex());
                    Bits4* vb = &rb->own;
                    vb->a = vb->a | bits.a;
                    vb->b = vb->b | bits.b;
                    vb->c = vb->c | bits.c;
                    vb->d = vb->d | bits.d;
                }
                i = i + 1;
            } while (i < count);
        }
    }
    else {
        memset(&masks.vis, -1, 16);
        memset(&masks.own, -1, 16);
    }
}

// FUNCTION: 0x00A29220
void IRoomLayout::SetSeen(int state, int immediate)
{
    seenState = state;
}

// The element at p, checked against the array's end as the exe has it inline: 0 when the array is empty.
static __forceinline GraphicsStructures::Object** SceneObjectOrNull(
    ECBase::ECDynArray<GraphicsStructures::Object*>& objects, GraphicsStructures::Object** p)
{
    if ((p == 0 ? 0 : (unsigned int)(objects.RawLast() - p)) != 0) {
        if (p > objects.RawLast()) _invalid_parameter_noinfo();
        if (p >= objects.RawLast()) _invalid_parameter_noinfo();
        return p;
    }
    return 0;
}

// FUNCTION: 0x00A29230
void* IRoomLayout::GetSceneObjectsBegin()
{
    if (!sceneObjects.empty()) {
        return SceneObjectOrNull(sceneObjects, sceneObjects.RawFirst());
    }
    return 0;
}
