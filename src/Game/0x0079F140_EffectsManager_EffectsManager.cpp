// Candidate for 0x0079F140 EffectsManager::~EffectsManager.

namespace ECMemory {
}

class EffectsManager {
public:
    ~EffectsManager();
    void** applyHandlers;
    void** removeHandlers;
};

// FUNCTION: 0x0079F140
EffectsManager::~EffectsManager()
{
    if (applyHandlers != 0) {
        ::operator delete(applyHandlers);
        applyHandlers = 0;
    }
    if (removeHandlers != 0) {
        ::operator delete(removeHandlers);
        removeHandlers = 0;
    }
}
