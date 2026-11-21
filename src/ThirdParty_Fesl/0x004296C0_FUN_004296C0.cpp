#include <stdio.h>
#include <string.h>
class FeslBuf { public: void Reset(); };
class FeslObject : public FeslBuf { public: char pad[0x18]; unsigned unk18; char pad1[0xc]; unsigned unk28; void FUN_00424580(unsigned, unsigned); void FUN_00424690(const char*, const char*); };
// Initializes a request and formats its queue of identifiers.
// FUNCTION: 0x004296C0
void __stdcall FUN_004296C0(FeslObject* obj, unsigned lid, unsigned gid, unsigned* ids, unsigned count) {
    int tempStorage[4];
    int queueStorage[128];
    char* temp = (char*)tempStorage;
    char* queue = (char*)queueStorage;
    obj->Reset();
    obj->unk18 = 0x55515545;
    obj->unk28 = 3;
    obj->FUN_00424580((unsigned)"LID", lid);
    obj->FUN_00424580((unsigned)"GID", gid);
    queue[0] = 0;
    for (unsigned i = 0; i < count; ++i) {
        if (i == 0) sprintf(temp, "%d", ids[i]);
        else sprintf(temp, ",%d", ids[i]);
        strcat(queue, temp);
    }
    if (count > 0) obj->FUN_00424690("QUEUE", queue);
}



