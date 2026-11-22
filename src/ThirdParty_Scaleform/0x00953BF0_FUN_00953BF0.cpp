#include "../../include/GFxLoadQueueEntryMT_LoadXML.h"

class GFxLoadVarsTask : public GFxTask {
public:
    int pad18[7];
    GFxLoadVarsTask(GFxLoadStates*, RefData*, RefData*) throw();
};

class GFxLoadQueueEntryMT_LoadVars : public GFxLoadQueueEntryMT {
public:
    GFxLoadQueueEntryMT_LoadVars(LoadRequest*, GFxMovieRoot*) throw();
    virtual ~GFxLoadQueueEntryMT_LoadVars() throw();
    virtual bool Run();
    Ptr<GFxLoadVarsTask> task;
    Ptr<GFxLoadStates> states;
};

// Constructs the load-vars queue entry and submits its task to the movie's task manager.
// FUNCTION: 0x00953BF0
GFxLoadQueueEntryMT_LoadVars::GFxLoadQueueEntryMT_LoadVars(LoadRequest* entry, GFxMovieRoot* movie) throw()
    : GFxLoadQueueEntryMT(entry, movie) {
    GFxLoadStates* loadStates = static_cast<GFxLoadStates*>(GFxLoadStates::operator new(sizeof(GFxLoadStates)));
    if (loadStates) {
        GRefCountBaseImpl* loader = root->unk28->unk14;
        loadStates = new (loadStates) GFxLoadStates(loader, root->vf00(), 0);
    } else {
        loadStates = 0;
    }
    states.Attach(loadStates);
    RefData path;
    root->FUN_0094E4C0(&path);

    GFxLoadVarsTask* memory = static_cast<GFxLoadVarsTask*>(GFxLoadVarsTask::operator new(sizeof(GFxLoadVarsTask)));
    GFxLoadVarsTask* loadTask = memory ? new (memory) GFxLoadVarsTask(states, &path, &entry->url) : 0;
    task.Attach(loadTask);
    TaskState* manager = root->GetTaskManager();
    manager->Submit(task.p);
    manager->Release();
}
