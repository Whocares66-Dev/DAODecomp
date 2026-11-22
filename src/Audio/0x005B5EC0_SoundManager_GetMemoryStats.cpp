#include "EclipsePrivate/CContentRenderer.h"  // verified class header (tools/adopt.py)
class SoundManager {
public:
    char pad0[0x90];
    EclipsePrivate::CContentRenderer* renderer;

    void GetMemoryStats(int* current, int* maximum);
};

// FUNCTION: 0x005B5EC0
void SoundManager::GetMemoryStats(int* current, int* maximum)
{
    if (renderer == 0) {
        if (current != 0) {
            *current = -1;
        }
        if (maximum != 0) {
            *maximum = -1;
        }
        return;
    }
    typedef void (__thiscall *MemoryStatsMethod)(EclipsePrivate::CContentRenderer*, int*, int*);
    reinterpret_cast<MemoryStatsMethod>((*reinterpret_cast<void***>(renderer))[19])(renderer, current, maximum);
}
