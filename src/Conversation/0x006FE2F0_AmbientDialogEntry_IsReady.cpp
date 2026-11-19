class Resource {
public:
    int UpdateLoadState();
};

class Resources {
public:
    Resource* resource;
    int State();
};

class AmbientDialogEntry {
public:
    char pad0[0x2C];
    bool armed;
    bool projectLoaded;
    char pad1[2];
    Resources faceResource;
    Resources bankResource;
    bool IsReady();
};

// FUNCTION: 0x006FE2F0
bool AmbientDialogEntry::IsReady()
{
    if (armed == false) {
        return false;
    }
    if (faceResource.resource != 0) {
        int iVar1 = faceResource.State();
        if (iVar1 < 2) {
            return false;
        }
        if (3 < iVar1) {
            return false;
        }
    }
    if (projectLoaded == false && bankResource.resource != 0) {
        int iVar1 = bankResource.State();
        if (iVar1 < 2) {
            return false;
        }
        if (3 < iVar1) {
            return false;
        }
    }
    return true;
}
