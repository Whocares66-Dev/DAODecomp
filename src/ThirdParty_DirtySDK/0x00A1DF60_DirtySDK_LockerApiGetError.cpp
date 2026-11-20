namespace DirtySDK {
struct LockerApi { int pad[0x62e9c / 4]; unsigned error; };
// FUNCTION: 0x00A1DF60 DirtySDK::LockerApiGetError
unsigned LockerApiGetError(LockerApi* locker)
{
    return locker->error;
}
}
