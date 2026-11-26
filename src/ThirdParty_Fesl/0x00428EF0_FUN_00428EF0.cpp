// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR

struct FeslMessageBuffer {
    char pad0[0x18];
    int unk18;
    char pad1C[0x0C];
    int unk28;
    void FUN_0041FE20();
    void FUN_00424580(const char* key, int value);
};

struct FeslLimitPair {
    int maxPlayers;
    int maxObservers;
};

struct FeslObserverCounts {
    int unk0;
    int numObservers;
};

class FeslUnknown_00428E90 {
public:
    void FUN_00428E90(FeslMessageBuffer* target, int status);
    void FUN_00428EF0(FeslMessageBuffer* target, int lid, int gid, int status, FeslLimitPair* limits, FeslObserverCounts* counts);
};

// Populates a FESL MAGU message with lobby/game IDs, join status, player limits, and observer counts.
// FUNCTION: 0x00428EF0
void FeslUnknown_00428E90::FUN_00428EF0(FeslMessageBuffer* target, int lid, int gid, int status, FeslLimitPair* limits, FeslObserverCounts* counts)
{
    target->FUN_0041FE20();
    target->unk18 = 0x5547414d;
    target->unk28 = 3;
    target->FUN_00424580("LID", lid);
    target->FUN_00424580("GID", gid);
    FUN_00428E90(target, status);
    target->FUN_00424580("MAX-PLAYERS", limits->maxPlayers);
    target->FUN_00424580("B-maxObservers", limits->maxObservers);
    target->FUN_00424580("B-numObservers", counts->numObservers);
}
