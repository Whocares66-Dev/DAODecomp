#include "Animation/AnimationManager.h"
#include "Multithreading/ScopedLock.h"

// The exe builds both cursors through std::pair's constructor out of line (0x005389F0), and pushes events through
// std::vector<void*>::push_back out of line (0x006F1340).
template<> std::pair<std::list<void*>::iterator, bool>::pair();
template<> void std::vector<void*>::push_back(void* const&);

// Raw room for the cursor erase() constructs.
struct CursorStorage { void* a; void* b; int c; };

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
