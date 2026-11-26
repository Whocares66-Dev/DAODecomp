#include "Animation/AnimationManager.h"
#include "Gff4/TemplateView.h"  // verified class header (tools/adopt.py)
#include "Gff4/StructReader.h"  // verified class header (tools/adopt.py)
#include "Animation/ModelAnimation.h"
#include "Resources.h"

extern int DAT_00AF046C;

// StructReader.h carries a minimal TemplateView declaration of its own.

namespace Clip {
class EventKey : public Gff4::StructReader {
public:
    unsigned int GetId();
};
}

// From src/Animation/0x0080E2F0_Core_ListQueue_DeleteAll.cpp
// FUNCTION: 0x0080E2F0
template<> void Core::ListQueue<void*>::DeleteAll() throw()
{
    for (iterator it = begin(); it != end(); ++it) {
        void* p = *it;
        if (p) ::operator delete(p);
    }
    clear();
}

// From src/Animation/0x0080E360_Clip_EventKey_GetId.cpp
// FUNCTION: 0x0080E360
unsigned int Clip::EventKey::GetId()
{
    int buf[4];
    unsigned int value = 0;
    unsigned int* field = static_cast<unsigned int*>(
        reinterpret_cast<Gff4::TemplateView*>(GetTemplateView(buf))->GetFieldByIndex(1));
    return ReadDword(field, &value);
}

// From src/Animation/0x0080F4A0_Animation_AnimationManager_LoadAnimation.cpp
// FUNCTION: 0x0080F4A0
Multithreading::SynchSafePointer<Animation::ModelAnimation> Animation::AnimationManager::LoadAnimation(const ECBase::ECString& name)
{
    Resources animRes = Resources::Find((void*)&name, DAT_00AF046C);
    if (animRes.resource == 0) {
        return Multithreading::SynchSafePointer<ModelAnimation>(0);
    } else {
        Multithreading::SynchSafePointer<ModelAnimation> result(0);
        unsigned pos = name.find_last_of(L".", 0xffffffff);
        ECBase::ECString evtName = name.CheckedSubstring(0, pos) + L".evt";
        Resources evtRes = Resources::Find((void*)&evtName, DAT_00AF046C);
        result = new ModelAnimation(&animRes, &evtRes);
        HandleArgument<ModelAnimation> arg;
        arg.handle = &result;
        this->RegisterAnimation(arg, name);
        return result;
    }
}
