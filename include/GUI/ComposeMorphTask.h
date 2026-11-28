#pragma once
// GUI::ComposeMorphTask, read from the exe: a Multithreading::Task (vftable
// 0x00B21F38, Execute in slot 2) that builds the paperdoll's head morph on a
// worker. Constructor 0x007C0AC0: Task(1) 0x004C4DA0, HeadPreset() 0x007BFD80
// at +0x1C, SynchSafePointer(0) 0x00534A70 at +0x7C, the two arguments at +0x84
// / +0x88, Event(0, 0) 0x004E60D0 at +0x8C; the destructor 0x007C0B60 undoes
// them in reverse (~Event 0x004E6140, Release 0x00538F30, ~HeadPreset
// 0x007BC080).
#include "Multithreading/Task.h"
#include "Multithreading/Event.h"
#include "Multithreading/SynchSafePointer.h"
#include "GUI/HeadPreset.h"
#include "ECBase/ECDynArray.h"
#include "ECBase/ECString.h"
#include <stddef.h>

namespace GraphicsStructures
{
class Object;
class Morph;
} // namespace GraphicsStructures

namespace GUI
{
class ComposeMorphTask : public Multithreading::Task
{
  public:
    ComposeMorphTask(GraphicsStructures::Object **model,
                     ECBase::ECDynArray<ECBase::ECString> *storedPartNames); // 0x007C0AC0 (ret 8)
    virtual ~ComposeMorphTask();                                             // 0x007C0B60
    virtual int Execute(float unused);                                       // slot 2, 0x00802E60 (ret 4, returns 3)
    // 0x00800670 (cdecl): when the model is missing or the part names differ from
    // the stored ones, deletes the model, builds a new one with
    // GraphicsStructuresManager slot 11 CreateMergeObject and stores the names.
    static void ReloadPartModel(GraphicsStructures::Object **model, ECBase::ECDynArray<ECBase::ECString> *partNames,
                                ECBase::ECDynArray<ECBase::ECString> *storedPartNames);

    char pad_0018[0x4];    // +0x18: nothing proven (Task ends at +0x18; the
                           // constructor leaves it)
    HeadPreset headPreset; // +0x1C
    Multithreading::SynchSafePointer<GraphicsStructures::Morph>
        morph;                                             // +0x7C: Execute clears it, then assigns the model's slot 57
                                                           // GetMorphSafePointer (operator= 0x004F4710)
    GraphicsStructures::Object **model;                    // +0x84: the first constructor argument;
                                                           // Execute and ReloadPartModel read *model
    ECBase::ECDynArray<ECBase::ECString> *storedPartNames; // +0x88: the second; ReloadPartModel's third argument
    Multithreading::Event done; // +0x8C: Execute sets it when finished (Event::Set 0x004E6100)
};
} // namespace GUI

typedef char GUI__ComposeMorphTask_off_headPreset[offsetof(GUI::ComposeMorphTask, headPreset) == 0x1C ? 1 : -1];
typedef char GUI__ComposeMorphTask_off_morph[offsetof(GUI::ComposeMorphTask, morph) == 0x7C ? 1 : -1];
typedef char GUI__ComposeMorphTask_off_done[offsetof(GUI::ComposeMorphTask, done) == 0x8C ? 1 : -1];
// the allocation 0x007C12BB pushes 0x90
typedef char GUI__ComposeMorphTask_size[sizeof(GUI::ComposeMorphTask) == 0x90 ? 1 : -1];
