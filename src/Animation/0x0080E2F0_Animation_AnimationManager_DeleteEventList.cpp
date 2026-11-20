#include <list>
namespace ECMemory { void __cdecl operator_delete(void*); }
namespace Animation {
class AnimationManager {
public:
    std::list<void*> events;
    void DeleteEventList() throw();
};
}
// FUNCTION: 0x0080E2F0
void Animation::AnimationManager::DeleteEventList() throw()
{
    for (std::list<void*>::iterator it = events.begin(); it != events.end(); ++it) {
        void* p = *it;
        if (p) ECMemory::operator_delete(p);
    }
    events.clear();
}

