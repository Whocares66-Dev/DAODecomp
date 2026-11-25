#pragma once
#include "Multithreading/Task.h"
#include "ECBase/ECString.h"
namespace ConstructObjectTaskTypes {
// 0x00577310 is an ECDynArray<MeshLightmapRecord>::Clear(bool) (byte argument, like 0x004F3BA0) that the address library
// names std::vector<MeshLightmapRecord>::_Tidy; the array is declared under that name until the library is reconciled
template<class T> class vector { public: void _Tidy(unsigned char); int pad0[4]; };
}
struct MeshLightmapRecord;
class QueueOwner;
namespace Multithreading {
class Event;
}
namespace GraphicsStructures {
class ObjectParams {
public:
 ObjectParams(); ObjectParams(const ObjectParams&); ~ObjectParams(); void* operator=(void*);
 ECBase::ECString name; ECBase::ECString name2; int unk38; void* name3; void* variant; ECBase::ECString word; ECBase::ECString pool; ConstructObjectTaskTypes::vector<MeshLightmapRecord> meshes;
};
class ConstructTask : public Multithreading::Task {
public:
 ConstructTask() : Multithreading::Task(5) { unk18 = 0; }
 union { Multithreading::Task* inner; int unk18; };
};
class ConstructObjectTask : public ConstructTask {
public:
 virtual ~ConstructObjectTask(); virtual int Execute(float);
 ConstructObjectTask(void*, void*, int, int); void Reset(void*, void*, int, int); ConstructObjectTask();
 ConstructObjectTask(void*, void*, void*, int, int, int, void*, void*, int, int);
 void* unk1C; ObjectParams unk20; int unkAC; int unkB0;
};
}

