#include "GUI/ComposeMorphTask.h"
#include "GraphicsStructures/GraphicsStructuresManager.h"
#include "GraphicsStructures/Object.h"
#include "WideStringStream.h"

// the exe calls the vector's size out of line (0x008714C0) in ReloadPartModel's
// loop
template __declspec(noinline) std::vector<ECBase::ECString>::size_type std::vector<ECBase::ECString>::size() const;

// From src/GUI/0x007C0AC0_GUI_ComposeMorphTask_ComposeMorphTask.cpp
namespace GUI
{
// FUNCTION: 0x007C0AC0
ComposeMorphTask::ComposeMorphTask(GraphicsStructures::Object **model,
                                   ECBase::ECDynArray<ECBase::ECString> *storedPartNames)
    : Multithreading::Task(1), morph(0), model(model), storedPartNames(storedPartNames), done(0, 0)
{
}

} // namespace GUI

// From src/GUI/0x007C0B60_GUI_ComposeMorphTask_ComposeMorphTask.cpp
namespace GUI
{
class __declspec(novtable) ComposeMorphTask;
}
namespace GUI
{
// FUNCTION: 0x007C0B60
ComposeMorphTask::~ComposeMorphTask()
{
}

} // namespace GUI

// From src/GUI/0x00800670_GUI_ComposeMorphTask_ReloadPartModel.cpp
namespace GUI
{
// FUNCTION: 0x00800670
void ComposeMorphTask::ReloadPartModel(GraphicsStructures::Object **model,
                                       ECBase::ECDynArray<ECBase::ECString> *partNames,
                                       ECBase::ECDynArray<ECBase::ECString> *storedPartNames)
{
    bool changed = false;
    if (*model != 0)
    {
        if (storedPartNames->InlineSize() == partNames->InlineSize())
        {
            unsigned int index = 0;
            if (partNames->size() > 0)
            {
                do
                {
                    if (static_cast<ECBase::ECString *>(partNames->At(index))
                            ->operator!=(static_cast<ECBase::ECString *>(storedPartNames->At(index))))
                    {
                        changed = true;
                        break;
                    }
                    index = index + 1;
                } while (index < partNames->size());
            }
        }
        else
        {
            changed = true;
        }
    }
    else
    {
        changed = true;
    }
    GraphicsStructures::GraphicsStructuresManager *mgr = GraphicsStructures::GraphicsStructuresManager::Get();
    if (changed)
    {
        delete *model;
        *model = static_cast<GraphicsStructures::Object *>(
            static_cast<Graphics::IBaseObject *>(mgr->CreateMergeObject(partNames, L"", -1, -1, 0)));
        *storedPartNames = *partNames;
    }
}

} // namespace GUI

// From src/GUI/0x00802E60_GUI_ComposeMorphTask_Execute.cpp
// FUNCTION: 0x00802E60
int GUI::ComposeMorphTask::Execute(float unused)
{
    static int s_counter;
    morph = 0;
    ComposeMorphTask::ReloadPartModel(model, &headPreset.names, storedPartNames);
    WideStringStream ss;
    ss.stream.clear();
    ss.stream << L"Head_Morph";
    int value = s_counter;
    s_counter = s_counter + 1;
    ss.stream.clear();
    ss.stream << (unsigned int)value;
    GraphicsStructures::GraphicsStructuresManager *g = GraphicsStructures::GraphicsStructuresManager::Get();
    Graphics::IBaseObject *object = *model;
    g->AddObjectMorphTargets(object, ss.str(), &headPreset);
    morph = *(*model)->GetMorphSafePointer();
    Multithreading::Task *task = statusTask;
    task->queuePriority = 3;
    done.Set();
    return 3;
}
