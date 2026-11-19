// Candidate for 0x0079F140 EffectsManager::~EffectsManager.

namespace ECMemory {
    void operator_delete(void* p);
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
        ECMemory::operator_delete(applyHandlers);
        applyHandlers = 0;
    }
    if (removeHandlers != 0) {
        ECMemory::operator_delete(removeHandlers);
        removeHandlers = 0;
    }
}
