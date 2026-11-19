namespace std {
class wstring {
    char pad[28];
public:
    wstring();
    ~wstring();
};
}

namespace ECBase {
namespace ECString {
void __cdecl Format(void* dest, unsigned short* format, ...);
}
}

namespace EC {
class CRoom {
public:
    CRoom(int index, int roomId);
    virtual ~CRoom();
    virtual void vf04();
    virtual void vf08();
    char pad0[0x10 - 0x4];
    void* owner10;
    char pad00[0x298 - 0x14];
    int field298;
    int field29c;
    int field2a0;
    char pad1[0x380 - 0x2a4];
};

void GetRoomResourceSizes(int mode, void* resourceName, bool flag, int* outSize, int* outGpuSize);

class ChunkManager {
public:
    char pad0[0x10];
    int field10;
    void* GetRoomName(int roomId);
    void* NewRoom(int index, int roomId);
};
}

namespace ECMemory {
bool __cdecl AllocateSubPools(int a, int b, void* idA, void* idB, void* extra);
}

// FUNCTION: 0x005C8D10
void* EC::ChunkManager::NewRoom(int index, int roomId)
{
    std::wstring name;
    void* resourceName = GetRoomName(index);
    int iVar3;
    if (*(unsigned int*)((char*)resourceName + 0x18) >= 8) {
        iVar3 = *(int*)((char*)resourceName + 4);
    } else {
        iVar3 = (int)resourceName + 4;
    }
    ECBase::ECString::Format(&name, (unsigned short*)L"%ls[0]", iVar3);
    int local_38;
    int local_34;
    GetRoomResourceSizes(0, resourceName, roomId == -3, &local_38, &local_34);
    int local_40;
    int local_3c;
    ECMemory::AllocateSubPools(local_38, local_34, &local_40, &local_3c, &name);
    CRoom* piVar4 = new CRoom(index, roomId);
    if (piVar4 != 0) {
        piVar4->field298 = local_40;
        piVar4->field2a0 = local_3c;
        piVar4->owner10 = this;
        piVar4->vf08();
    }
    return piVar4;
}
