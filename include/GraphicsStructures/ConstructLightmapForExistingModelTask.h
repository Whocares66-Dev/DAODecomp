#pragma once
namespace Multithreading {
class Task {
public:
    virtual ~Task() {}
    virtual int RunInline(float timeout);
    virtual int Execute(float timeout);
    virtual void RemoveFromQueue();
    virtual void Slot4();
    int pad[5];
};
}
namespace GraphicsStructures {
class ConstructTask : public Multithreading::Task { public: void* params; };
class ConstructObjectTask : public ConstructTask {
public:
    ConstructObjectTask(void* existingObject, void* event, int word, int pool);
    virtual ~ConstructObjectTask();
    virtual int Execute(float timeout);
    char pad[0x98];
};
class ConstructLightmapForExistingModelTask : public ConstructObjectTask {
public:
    ConstructLightmapForExistingModelTask(void* existingObject, void* event, void* params, int word, int pool);
    virtual ~ConstructLightmapForExistingModelTask() {}
    virtual int Execute(float timeout);
};
}

