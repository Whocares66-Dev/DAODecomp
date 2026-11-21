#include "../../include/GUI/ComposeMorphTask.h"

static __forceinline std::ios_base* VIos(void* sub)
{
    return (std::ios_base*)((char*)sub + ((int*)(*(int**)sub))[1]);
}

// From src/GUI/0x007C0AC0_GUI_ComposeMorphTask_ComposeMorphTask.cpp
namespace GUI {
// FUNCTION: 0x007C0AC0
ComposeMorphTask::ComposeMorphTask(void* headPartsSlot, void* partNamesSlot)
    : Multithreading::Task(1), sync(0), unk84((int)headPartsSlot), unk88((int)partNamesSlot), event(0, 0)
{
}

}

// From src/GUI/0x007C0B60_GUI_ComposeMorphTask_ComposeMorphTask.cpp
namespace GUI { class __declspec(novtable) ComposeMorphTask; }
namespace GUI {
// FUNCTION: 0x007C0B60
ComposeMorphTask::~ComposeMorphTask() {
}

}

// From src/GUI/0x00800670_GUI_ComposeMorphTask_ReloadPartModel.cpp
namespace GUI {
// FUNCTION: 0x00800670
void ComposeMorphTask::ReloadPartModel(void* model, void* newPartNames, void* storedPartNames)
{
    bool changed = false;
    if (*(int*)model != 0) {
        unsigned int storedCount;
        if (((ECBase::ECDynArray<ECBase::ECString>*)storedPartNames)->begin == 0) {
            storedCount = 0;
        } else {
            storedCount = ((ECBase::ECDynArray<ECBase::ECString>*)storedPartNames)->end - ((ECBase::ECDynArray<ECBase::ECString>*)storedPartNames)->begin;
        }
        unsigned int freshCount;
        if (((ECBase::ECDynArray<ECBase::ECString>*)newPartNames)->begin == 0) {
            freshCount = 0;
        } else {
            freshCount = ((ECBase::ECDynArray<ECBase::ECString>*)newPartNames)->end - ((ECBase::ECDynArray<ECBase::ECString>*)newPartNames)->begin;
        }
        if (storedCount == freshCount) {
            unsigned int index = 0;
            if (((std::vector<std::wstring>*)newPartNames)->size() > 0) {
                do {
                    if (((ECBase::ECString*)((Core*)newPartNames)->VectorAtOrEmpty<std::wstring>(index))->operator!=((ECBase::ECString*)((Core*)storedPartNames)->VectorAtOrEmpty<std::wstring>(index))) {
                        changed = true;
                        break;
                    }
                    index = index + 1;
                } while (index < ((std::vector<std::wstring>*)newPartNames)->size());
            }
        } else {
            changed = true;
        }
    } else {
        changed = true;
    }
    GraphicsStructures::GraphicsStructuresManager* mgr = GraphicsStructures::GraphicsStructuresManager::Get();
    if (changed) {
        delete *(PartModel**)model;
        {
        std::wstring name(L"");
        void* r = mgr->Lookup(newPartNames, &name, -1, -1, 0);
        *(int*)model = r ? (int)r - 8 : 0;
        }
        ((ECBase::ECDynArray<ECBase::ECString>*)storedPartNames)->operator=(newPartNames);
    }
}

}

// From src/GUI/0x00802E60_GUI_ComposeMorphTask_Execute.cpp
// FUNCTION: 0x00802E60
int GUI::ComposeMorphTask::Execute(float unused)
{
    static int s_counter;
    ((General::SafePointer*)&sync)->Assign(0);
    ComposeMorphTask::ReloadPartModel((void*)unk84, (void*)&headPreset, (void*)unk88);
    WStringStream ss;
    std::ios_base* ios = VIos(&ss);
    int st1 = ios->state28 != 0 ? 0 : 4;
    ios->clear(st1, false);
    std::operator<<(*(WOstream*)((char*)&ss + 8), L"Head_Morph");
    int value = s_counter;
    s_counter = s_counter + 1;
    std::ios_base* ios2 = VIos(&ss);
    int st2 = ios2->state28 != 0 ? 0 : 4;
    ios2->clear(st2, false);
    ((WOstream*)((char*)&ss + 8))->operator<<((unsigned int)value);
    GraphicsStructuresManager* g = GraphicsStructuresManager::Get();
    int* piVar3 = (int*)unk84;
    int b4;
    if (*piVar3 != 0) {
        b4 = *(volatile int*)piVar3 + 8;
    } else {
        b4 = 0;
    }
    g->vf40(b4, ((StreamBufStub*)&ss)->FUN_004D2660(), (void*)&headPreset);
    PartModelHolder* h = *(PartModelHolder**)unk84;
    void* r = h->vfE4();
    ((ResourceHandle*)&sync)->operator=(r);
    int* t8 = unk8;
    t8[1] = 3;
    event.Set();
    return 3;
}
