#include "Animation/AnimationManager.h"
#include "Multithreading/ScopedLock.h"
#include "ECBase/ECString.h"

template<> std::pair<std::list<void*>::iterator, bool>::pair();

template<> void std::vector<void*>::push_back(void* const&);

struct CursorStorage { void* a; void* b; int c; };


// From src/Animation/0x0080E280_Animation_AnimationManager_Update.cpp
// FUNCTION: 0x0080E280
void Animation::AnimationManager::Update(double now)
{
    double dt = now - this->lastTime;
    if (!(dt < 0.10000000149011612)) {
        dt = 0.10000000149011612;
    }
    this->frameDelta80 = dt;
    this->frameDelta80 *= this->timeScale;
    this->time70 += this->frameDelta80;
    if (this->paused != 0) {
        this->frameDelta88 = 0;
        this->lastTime = now;
        return;
    }
    this->frameDelta88 = this->frameDelta80;
    this->time78 += this->frameDelta80;
    this->lastTime = now;
}

// From src/Animation/0x0080E2E0_Animation_AnimationManager_FlushCache.cpp
// FUNCTION: 0x0080E2E0
void Animation::AnimationManager::FlushCache()
{
    PurgeReleased();
}

// From src/Animation/0x0080E3A0_Animation_AnimationManager_ClearEvents.cpp
// FUNCTION: 0x0080E3A0
void Animation::AnimationManager::ClearEvents(unsigned char which)
{
    Multithreading::ScopedLock lock(&mutexE0, true);
    Core::ListQueue<void*>* p = &listA0;
    if ((which & 1) == 0) {
        p = &listB0;
    }
    if (p->size() != 0) {
        p->DeleteAll();
    }
}

// From src/Animation/0x0080E8C0_Animation_AnimationManager_PopEvent.cpp
// FUNCTION: 0x0080E8C0
void* Animation::AnimationManager::PopEvent(unsigned char which)
{
    Multithreading::ScopedLock lock(&mutexE0, true);
    void* result = 0;
    Core::ListQueue<void*>* p = &listA0;
    if ((which & 1) == 0) {
        p = &listB0;
    }
    if (p->size() != 0) {
        result = p->PopFront();
    }
    return result;
}

// From src/Animation/0x0080EFF0_Animation_AnimationManager_AddEvent.cpp
// FUNCTION: 0x0080EFF0
void Animation::AnimationManager::AddEvent(void* event, unsigned char targets)
{
    if (event != 0) {
        Multithreading::ScopedLock lock(&mutexE0, true);
        if ((targets & 1) != 0) {
            listA0.push_back(event);
        }
        if ((targets & 2) != 0) {
            listB0.push_back(event);
        }
    }
}

// From src/Animation/0x0080F380_Animation_AnimationManager_TakeEventsFor.cpp
// FUNCTION: 0x0080F380
void Animation::AnimationManager::TakeEventsFor(int owner, ECBase::ECDynArray<void*>& out, void* which)
{
    Multithreading::ScopedLock lock(&mutexE0, true);
    ECBase::ECList<void*>::Cursor found;
    ECBase::ECList<void*>::Cursor key;
    CursorStorage tmp;
    Core::ListQueue<void*>* list = ((unsigned int)which & 1) ? &listA0 : &listB0;
    which = *list->GetFirst(&found);
    while (found.second == true) {
        if (which != 0 && *(int*)((char*)which + 0x14) == owner) {
            key.second = found.second;
            key.first = found.first;
            void* next = *list->GetNext_0xC(&found);
            out.push_back(which);
            list->erase(&tmp, &key);
            which = next;
        } else {
            which = *list->GetNext_0xC(&found);
        }
    }
}

// From src/Animation/0x0080F650_Animation_AnimationManager_FindTree.cpp
// FUNCTION: 0x0080F650
Multithreading::SynchSafePointer<Animation::AnimationTree> Animation::AnimationManager::FindTree(const ECBase::ECString& name) {
    Multithreading::ScopedLock lock(&mutexC0, false);
    lock.Lock(-1);
    static ECBase::ECString s_keyString;
    ((ECBase::ECString*)&name)->ToLowerAscii(s_keyString);
    Multithreading::SynchSafePointer<AnimationTree> out(0);
    WStringMap<Multithreading::SynchSafePointer<AnimationTree> >::FindResult r = trees.Find(s_keyString);
    if (r.found) {
        const Multithreading::SynchSafePointer<AnimationTree>& v = r.it->second;
        out = v;
        if (out.target != 0) out.MakeStrong();
    }
    lock.Unlock();
    return out;
}

// From src/Animation/0x0080F780_Animation_AnimationManager_FindAnimation.cpp
// FUNCTION: 0x0080F780
Multithreading::SynchSafePointer<Animation::ModelAnimation> Animation::AnimationManager::FindAnimation(const ECBase::ECString& name) {
    Multithreading::ScopedLock lock(&mutexC0, false);
    lock.Lock(-1);
    static ECBase::ECString s_keyString;
    ((ECBase::ECString*)&name)->ToLowerAscii(s_keyString);
    Multithreading::SynchSafePointer<ModelAnimation> out(0);
    WStringMap<Multithreading::SynchSafePointer<ModelAnimation> >::FindResult r = animations.Find(s_keyString);
    if (r.found) {
        const Multithreading::SynchSafePointer<ModelAnimation>& v = r.it->second;
        out = v;
        if (out.target != 0) out.MakeStrong();
    }
    lock.Unlock();
    return out;
}

// From src/Animation/0x0080F8B0_Animation_AnimationManager_GetAnimation.cpp
// FUNCTION: 0x0080F8B0
Multithreading::SynchSafePointer<Animation::ModelAnimation> Animation::AnimationManager::GetAnimation(const ECBase::ECString& name)
{
    Multithreading::SynchSafePointer<ModelAnimation> local = this->FindAnimation(name);
    if (local.target != 0) {
        return local;
    }
    return this->LoadAnimation(name);
}

// From src/Animation/0x00810210_Animation_AnimationManager_AnimationManager.cpp
// FUNCTION: 0x00810210
Animation::AnimationManager::AnimationManager()
    : animations(Multithreading::SynchSafePointer<ModelAnimation>(0)),
      trees(Multithreading::SynchSafePointer<AnimationTree>(0)),
      unk90(0),
      listA0(0),
      listB0(0),
      mutexC0(true, 6),
      mutexE0(true, 6)
{
    time70 = 0.0;
    paused = 0;
    time78 = 0.0;
    lastTime = 0.0;
    timeScale = 1.0;
}

// From src/Animation/0x00810300_Animation_AnimationManager_SetPaused.cpp
// FUNCTION: 0x00810300
void Animation::AnimationManager::SetPaused(unsigned char paused)
{
    this->paused = paused;
}

// From src/Animation/0x00810310_Animation_AnimationManager_SetTimeScale.cpp
// FUNCTION: 0x00810310
void Animation::AnimationManager::SetTimeScale(double scale)
{
    timeScale = scale;
}

// From src/Animation/0x00810320_Animation_AnimationManager_GetTime.cpp
// FUNCTION: 0x00810320
double Animation::AnimationManager::GetTime(bool game)
{
    if (game) {
        return time78;
    }
    return time70;
}

// From src/Animation/0x00810340_Animation_AnimationManager_GetFrameDelta.cpp
// FUNCTION: 0x00810340
double Animation::AnimationManager::GetFrameDelta(bool game)
{
    if (game)
        return frameDelta88;
    return frameDelta80;
}

// From src/Animation/0x00810360_Animation_AnimationManager_AnimationManager.cpp
// FUNCTION: 0x00810360
Animation::AnimationManager::~AnimationManager()
{
    if (unk90 != 0) {
        unk90->vf00(1);
    }
    FlushCache();
}

// From src/Animation/0x008107F0_Animation_AnimationManager_Get.cpp
// FUNCTION: 0x008107F0
Animation::AnimationManager* Animation::AnimationManager::Get()
{
    static Animation::AnimationManager s_instance;
    return &s_instance;
}

// From src/Animation/0x00810B50_Animation_AnimationManager_RegisterAnimation.cpp
// FUNCTION: 0x00810B50
void Animation::AnimationManager::RegisterAnimation(HandleArgument<ModelAnimation> clip, const ECBase::ECString& name)
{
    Multithreading::ScopedLock lock(&this->mutexC0, false);
    lock.Lock(-1);
    ECBase::ECString s;
    name.ToLowerAscii(s);
    Multithreading::SynchSafePointer<ModelAnimation>& slot = this->animations.map[s];
    clip.AssignTo(slot);
    this->animations.map[s].MakeWeak();
    lock.Unlock();
}

// From src/Animation/0x00810C40_Animation_AnimationManager_RegisterTree.cpp
// FUNCTION: 0x00810C40
void Animation::AnimationManager::RegisterTree(HandleArgument<AnimationTree> tree, const ECBase::ECString& name)
{
    Multithreading::ScopedLock lock(&this->mutexC0, false);
    lock.Lock(-1);
    ECBase::ECString s;
    name.ToLowerAscii(s);
    Multithreading::SynchSafePointer<AnimationTree>& slot = this->trees.map[s];
    tree.AssignTo(slot);
    this->trees.map[s].MakeWeak();
    lock.Unlock();
}
