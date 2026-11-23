#pragma once

#include "CContentBank.h"

namespace EclipsePrivate {
class CContentBank_FMOD : public CContentBank {
public:
    CContentBank_FMOD() { handle = 0; }
    virtual ~CContentBank_FMOD();
    virtual bool Load();
    virtual bool PrecacheGroup(void* group, bool precache);
    virtual bool Precache(bool precache);
    virtual unsigned GetMemoryUsedKB();
    virtual bool GetGroupProperty(std::wstring* group, std::wstring* property, int* value);
    void Unload();
};
}
