class AcceptDataTarget {
public:
    virtual void Accept();
};

#include "GameMode.h"

// FUNCTION: 0x006942A0
bool GameMode::AcceptData(void* data)
{
    if (data != 0) {
        static_cast<AcceptDataTarget*>(data)->Accept();
    }
    return true;
}
