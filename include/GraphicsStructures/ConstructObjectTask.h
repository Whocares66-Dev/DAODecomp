#pragma once
namespace ConstructObjectTaskTypes {
class wstring { public: ~wstring(); void operator=(const wstring&); int pad0[7]; };
template<class T> class vector { public: void _Tidy(unsigned char); int pad0[4]; };
}
struct MeshLightmapRecord;
class QueueOwner;
namespace Multithreading {
class Event;
class Task { public: Task(int); virtual ~Task() {} virtual int RunInline(float); virtual int Execute(float); virtual Task* RemoveFromQueue(QueueOwner*); virtual int GetStageCount(); int pad0[5]; };
}
namespace GraphicsStructures {
class ObjectParams {
public:
 ObjectParams(); ObjectParams(const ObjectParams&); ~ObjectParams(); void* operator=(void*);
 ConstructObjectTaskTypes::wstring name; ConstructObjectTaskTypes::wstring name2; int unk38; void* name3; void* variant; ConstructObjectTaskTypes::wstring word; ConstructObjectTaskTypes::wstring pool; ConstructObjectTaskTypes::vector<MeshLightmapRecord> meshes;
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

