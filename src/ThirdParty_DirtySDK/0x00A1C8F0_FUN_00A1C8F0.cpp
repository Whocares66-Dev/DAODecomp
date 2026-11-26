namespace DirtySDK {

struct LockerFile {
    char pad00[0x190];
    int id;
};

struct LockerApi {
    char pad00[0x22c];
    int count;
    char pad230[0xc];
    LockerFile files[1];
};

// Finds a file entry in LockerApi's directory by id, optionally writing its index.
// FUNCTION: 0x00A1C8F0
static LockerFile* FUN_00A1C8F0(LockerApi* api, int id, int* pIndex) {
    for (int i = 0; i < api->count; ++i) {
        if (api->files[i].id == id) {
            if (pIndex != 0) {
                *pIndex = i;
            }
            return &api->files[i];
        }
    }
    return 0;
}

LockerFile* LockerApiFindFile_Caller(LockerApi* api, int id, int* pIndex) {
    return FUN_00A1C8F0(api, id, pIndex);
}

}
