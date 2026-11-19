#include <windows.h>

#pragma pack(push, 1)
struct AreaListArgs {
    int words[16];
    char tail;
};
#pragma pack(pop)

class CSAreaList {
public:
    CSAreaList(AreaListArgs args);
    virtual ~CSAreaList() {}
    char pad4[0xe0 - 4];
};

class CCModule {
public:
    char pad0[0x2CC];
    CSAreaList* areaList;
    void CreateAreaList(AreaListArgs* name);
};

// FUNCTION: 0x005FE170
void CCModule::CreateAreaList(AreaListArgs* name)
{
    if (areaList == 0) {
        areaList = new CSAreaList(*name);
    }
}
