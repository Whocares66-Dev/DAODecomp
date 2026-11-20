// Candidate for 0x004287A0 FUN_004287A0. Check: python tools/daocheck.py <this file>

class FeslRequest {
public:
    int pad0[6];
    unsigned unk18;
    void FUN_0041FE20();
    void FUN_00424690(const char*, const char*);
    void FUN_00424580(const char*, int);
};

extern const char* DAT_00BF1AFC;

// Stand-in owner: the function receives its `this` in ecx (edi), and both callees are called with it.
class FeslHost {
public:
    void FUN_00428640(FeslRequest* request, const char* key, int ownerType, int minRank, int maxRank, unsigned periodId, int periodPast, int rankOrder);
    void FUN_00428530(FeslRequest* request, const char** values, unsigned count);
    void FUN_004287A0(FeslRequest* request, const char* key, int ownerType, int minRank, int maxRank, unsigned periodId, int periodPast, const char** values, unsigned count, int rankOrder);
};

// Writes the TXN header to the request, then the ranking keys and the indexed values.
// FUNCTION: 0x004287A0
void FeslHost::FUN_004287A0(FeslRequest* request, const char* key, int ownerType, int minRank, int maxRank, unsigned periodId, int periodPast, const char** values, unsigned count, int rankOrder)
{
    const char* txn = DAT_00BF1AFC;
    request->FUN_0041FE20();
    request->unk18 = 0x72616e6b;
    request->FUN_00424690("TXN", txn);
    FUN_00428640(request, key, ownerType, minRank, maxRank, periodId, periodPast, rankOrder);
    FUN_00428530(request, values, count);
}
