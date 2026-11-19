// Candidate for 0x00577550 GraphicsStructures::ConstructLightmapForExistingModelTask::ConstructLightmapForExistingModelTask.

namespace GraphicsStructures {
class ConstructTask {
public:
};

class ConstructObjectTask : public ConstructTask {
public:
    ConstructObjectTask(void* existingObject, void* event, int word, int pool);
    virtual ~ConstructObjectTask() {}
    char pad[0x14];
    void* params;
};

class ConstructLightmapForExistingModelTask : public ConstructObjectTask {
public:
    ConstructLightmapForExistingModelTask(void* existingObject, void* event, void* params, int word, int pool);
    virtual ~ConstructLightmapForExistingModelTask() {}
};
}

// FUNCTION: 0x00577550
GraphicsStructures::ConstructLightmapForExistingModelTask::ConstructLightmapForExistingModelTask(void* existingObject, void* event, void* params, int word, int pool)
    : GraphicsStructures::ConstructObjectTask(existingObject, event, word, pool)
{
    this->params = params;
}
