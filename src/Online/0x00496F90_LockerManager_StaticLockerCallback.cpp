// Candidate for 0x00496F90 LockerManager::StaticLockerCallback.

class LockerManager {
public:
    void LockerCallback(void* handle, int event, void* fileName, void* locker);
    static void __cdecl StaticLockerCallback(void* handle, int event, void* fileName, void* locker);
};

extern LockerManager* g_lockerManager;

// FUNCTION: 0x00496F90
void __cdecl LockerManager::StaticLockerCallback(void* handle, int event, void* fileName, void* locker)
{
    g_lockerManager->LockerCallback(handle, event, fileName, locker);
}
