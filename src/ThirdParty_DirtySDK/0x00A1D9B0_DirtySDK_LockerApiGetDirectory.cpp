namespace DirtySDK {
struct LockerApi {
    int pad0[0x1cc / 4];
    int directory[(0x230 - 0x1cc) / 4];
    int count;
};

// FUNCTION: 0x00A1D9B0
void* LockerApiGetDirectory(LockerApi* locker) {
    if (locker->count > 0) {
        return &locker->directory;
    }
    return 0;
}
}
