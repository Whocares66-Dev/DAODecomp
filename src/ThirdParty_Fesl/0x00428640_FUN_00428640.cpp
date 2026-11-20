class FeslRequest {
public:
    void FUN_00424690(const char*, const char*);
    void FUN_00424580(const char*, int);
};
int FUN_0041E160(unsigned value);

// Adds key and ranking parameters to the request.
// FUNCTION: 0x00428640
void __stdcall FUN_00428640(FeslRequest* request, const char* key, int ownerType, int minRank, int maxRank, unsigned periodId, int periodPast, int rankOrder)
{
    request->FUN_00424690("key", key);
    request->FUN_00424580("ownerType", ownerType);
    request->FUN_00424580("minRank", minRank);
    request->FUN_00424580("maxRank", maxRank);
    request->FUN_00424580("periodId", FUN_0041E160(periodId));
    request->FUN_00424580("periodPast", periodPast);
    request->FUN_00424580("rankOrder", rankOrder);
}
