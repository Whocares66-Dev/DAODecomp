#include "Animation/AnimationManager.h"
#include "Multithreading/ScopedLock.h"

// FUNCTION: 0x0080F160
void Animation::AnimationManager::PurgeReleased()
{
    Multithreading::ScopedLock lock(&mutexC0, false);
    lock.Lock(-1);
    {
        typedef WStringMap<Multithreading::SynchSafePointer<ModelAnimation> > Cache;
        Cache::Map& entries = animations.map;
        unsigned int count = entries.size();
        Cache::FindResult current;
        if (count != 0) {
            current.it = entries.begin();
            current.found = true;
            do {
                const Multithreading::SynchSafePointer<ModelAnimation>& value =
                    current.found ? current.it->second : animations.defaultValue;
                Cache::FindResult previous;
                previous.it = current.it;
                previous.found = current.found;
                if (current.found) {
                    ++current.it;
                    if (current.it == entries.end())
                        current.found = false;
                }
                if (!value.IsValid() && previous.found)
                    entries.erase(previous.it);
            } while (current.found);
        }
    }
    {
        typedef WStringMap<Multithreading::SynchSafePointer<AnimationTree> > Cache;
        Cache::Map& entries = trees.map;
        Cache::FindResult current;
        if (!entries.empty()) {
            current.it = entries.begin();
            current.found = true;
            do {
                const Multithreading::SynchSafePointer<AnimationTree>& value =
                    current.found ? current.it->second : trees.defaultValue;
                Cache::FindResult previous;
                previous.it = current.it;
                previous.found = current.found;
                if (current.found) {
                    ++current.it;
                    if (current.it == entries.end())
                        current.found = false;
                }
                if (!value.IsValid() && previous.found)
                    entries.erase(previous.it);
            } while (current.found);
        }
    }
    lock.Unlock();
}
