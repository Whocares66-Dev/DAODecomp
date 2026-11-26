
// From src/ThirdParty_Scaleform/0x00416FF0_TryAcquire_GEvent_UAE_NXZ.cpp
class GEvent
{
public:
    virtual bool CanAcquire();
    virtual bool TryAcquire();
};

// FUNCTION: 0x00416FF0
bool GEvent::TryAcquire()
{
    return ((GEvent*)((char*)this - 0x14))->TryAcquire();
}

// From src/ThirdParty_Scaleform/0x004182A0_TryAcquire_GMutex_UAE_NXZ.cpp
class GMutexImpl
{
public:
    bool TryLock();
};
class GMutex
{
public:
    virtual bool TryAcquire();
};
// FUNCTION: 0x004182A0
bool GMutex::TryAcquire()
{
    return ((GMutexImpl*)((char*)this - 0x14))->TryLock();
}
