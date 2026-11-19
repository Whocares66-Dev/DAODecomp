// Candidate for 0x0079F110 EffectsManager::MarkStaticsInitialized. Check: python tools/daocheck.py <this file>

class EffectsManager {
public:
    static bool s_staticsInitialized;
    static void MarkStaticsInitialized();
};

// FUNCTION: 0x0079F110
void EffectsManager::MarkStaticsInitialized()
{
    if (s_staticsInitialized != true) {
        s_staticsInitialized = true;
    }
}
