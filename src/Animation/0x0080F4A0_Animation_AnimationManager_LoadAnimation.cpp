#include "Animation/AnimationManager.h"
#include "Animation/ModelAnimation.h"
#include "Resources.h"

extern int DAT_00AF046C;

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
