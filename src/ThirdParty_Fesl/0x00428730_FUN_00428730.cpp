// Candidate for 0x00428730 FUN_00428730. Check: python tools/daocheck.py <this file>

class FeslRequest {
public:
    char pad0[0x18];
    unsigned unk18;
    void FUN_0041FE20();
    void FUN_00424690(const char*, const char*);
    void FUN_00424580(const char*, int);
};

extern const char* DAT_00BF1AF0;

// Stand-in for the class of ecx (this); its name is not in the packet.
class FeslOwner {
public:
    void FUN_00428640(FeslRequest* request, const char* key, int ownerType, int minRank, int maxRank, unsigned periodId, int periodPast, int rankOrder);
    void FUN_00428730(FeslRequest* request, const char* key, int minRank, int maxRank, unsigned periodId, int periodPast, int rankOrder);
};

// FUNCTION: 0x00428730
void FeslOwner::FUN_00428730(FeslRequest* request, const char* key, int minRank, int maxRank, unsigned periodId, int periodPast, int rankOrder)
{
    const char* pcVar1 = DAT_00BF1AF0;
    request->FUN_0041FE20();
    request->unk18 = 0x72616e6b;
    request->FUN_00424690("TXN", pcVar1);
    this->FUN_00428640(request, key, 1, minRank, maxRank, periodId, periodPast, rankOrder);
    request->FUN_00424580("includeUser", 1);
}
