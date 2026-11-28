#include "dao_vc8_intrin.h"
#pragma intrinsic(_ReadWriteBarrier)
#ifndef WIN32
#define WIN32
#endif
#include <fmod_event.hpp>
#include <fmod_memoryinfo.h>
#include "EclipsePrivate/CContentBank_FMOD.h"

extern FMOD::EventSystem *g_fmodEventSystem;

// From src/Audio/0x005BF950_EclipsePrivate_CContentBank_FMOD_Unload.cpp
// FUNCTION: 0x005BF950
void EclipsePrivate::CContentBank_FMOD::Unload()
{
    if (handle)
    {
        handle->release();
        handle = 0;
    }
}

// From
// src/Audio/0x005BF970_EclipsePrivate_CContentBank_FMOD_GetMemoryUsedKB.cpp
// FUNCTION: 0x005BF970
unsigned int EclipsePrivate::CContentBank_FMOD::GetMemoryUsedKB()
{
    if (handle)
    {
        unsigned int bytes = 0;
        if (handle->getMemoryInfo(FMOD_MEMBITS_ALL, FMOD_EVENT_MEMBITS_ALL, &bytes, 0) == FMOD_OK)
        {
            return bytes >> 10;
        }
    }
    return 0xffffffff;
}

// From
// src/Audio/0x005C0940_EclipsePrivate_CContentBank_FMOD_CContentBank_FMOD.cpp
// FUNCTION: 0x005C0940
EclipsePrivate::CContentBank_FMOD::~CContentBank_FMOD()
{
    Unload();
}

// From src/Audio/0x005C1240_EclipsePrivate_CContentBank_FMOD_Precache.cpp
// FUNCTION: 0x005C1240
bool EclipsePrivate::CContentBank_FMOD::Precache(bool param_1)
{
    if (handle == 0)
    {
        return false;
    }
    int count;
    if (handle->getNumGroups(&count) != FMOD_OK)
    {
        return false;
    }
    int i = 0;
    while (i < count)
    {
        FMOD::EventGroup *group;
        if (handle->getGroupByIndex(i, false, &group) == FMOD_OK)
        {
            if ((param_1
                     ? group->loadEventData(FMOD_EVENT_RESOURCE_SAMPLES, FMOD_EVENT_DEFAULT)
                     : group->loadEventData(FMOD_EVENT_RESOURCE_STREAMS_AND_SAMPLES, FMOD_EVENT_DEFAULT)) == FMOD_OK)
            {
                ++i;
                continue;
            }
            ECBase::ECString msg;
            ECBase::ECString::Format(&msg, L" Failed to precache fmod project %s", name.c_str());
            return false;
        }
        {
            ECBase::ECString msg;
            ECBase::ECString::Format(&msg, L" Failed to precache fmod project %s", name.c_str());
            return false;
        }
    }
    return true;
}

// From src/Audio/0x005C2050_EclipsePrivate_CContentBank_FMOD_Load.cpp
// FUNCTION: 0x005C2050
bool EclipsePrivate::CContentBank_FMOD::Load()
{
    FMOD::EventSystem *fm = g_fmodEventSystem;
    if (fm == 0)
    {
        _ReadWriteBarrier();
        return false;
    }
    int hr;
    {
        ECBase::ECString path;
        path = name + L".fev";
        hr = fm->load(path.ToNarrow().c_str(), 0, &handle);
    }
    if (hr != 0)
    {
        _ReadWriteBarrier();
        return false;
    }
    return true;
}

// From src/Audio/0x005C2160_EclipsePrivate_CContentBank_FMOD_PrecacheGroup.cpp
// FUNCTION: 0x005C2160
bool EclipsePrivate::CContentBank_FMOD::PrecacheGroup(ECBase::ECString *param_1, bool param_2)
{
    if (handle == 0)
    {
        return false;
    }
    ECBase::PoolCharString buf = param_1->ToNarrow();
    FMOD::EventGroup *group;
    FMOD_RESULT r = handle->getGroup(buf.c_str(), false, &group);
    if (r == FMOD_OK)
    {
        FMOD_RESULT rr;
        if (param_2)
            rr = group->loadEventData(FMOD_EVENT_RESOURCE_SAMPLES, FMOD_EVENT_DEFAULT);
        else
            rr = group->loadEventData(FMOD_EVENT_RESOURCE_STREAMS_AND_SAMPLES, FMOD_EVENT_DEFAULT);
        if (rr == FMOD_OK)
        {
            return true;
        }
        ECBase::ECString tmp;
        ECBase::ECString::Format(&tmp, L" Failed to precache event group from fmod project %s", name.c_str());
    }
    return false;
}

// From
// src/Audio/0x005C2290_EclipsePrivate_CContentBank_FMOD_GetGroupProperty.cpp
// FUNCTION: 0x005C2290
bool EclipsePrivate::CContentBank_FMOD::GetGroupProperty(ECBase::ECString *groupName, ECBase::ECString *propertyName,
                                                         int *outValue)
{
    if (handle)
    {
        ECBase::PoolCharString narrowGroup = groupName->ToNarrow();
        FMOD::EventGroup *group;
        FMOD_RESULT result = handle->getGroup(narrowGroup.c_str(), false, &group);
        if (result == FMOD_OK)
        {
            ECBase::PoolCharString narrowProperty = propertyName->ToNarrow();
            int value;
            result = group->getProperty(narrowProperty.c_str(), &value);
            if (result == FMOD_OK)
            {
                *outValue = value;
                return true;
            }
        }
    }
    return false;
}
