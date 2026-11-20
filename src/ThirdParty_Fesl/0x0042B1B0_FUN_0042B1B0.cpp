struct Unnamed {
    char pad0[0x18];
    int unk18;
    void FUN_0041FE20();
    void FUN_00424690(const char*, const char*);
    void FUN_00424580(const char*, int);
};
extern const char* DAT_00BF15B0;
// Initializes a request with screen-name search parameters.
// FUNCTION: 0x0042B1B0
void __stdcall FUN_0042B1B0(Unnamed* message, const char* name, int searchType, char retrieve, int chunkSize)
{
    const char* txn = DAT_00BF15B0;
    message->FUN_0041FE20();
    message->unk18 = 0x61636374;
    message->FUN_00424690("TXN", txn);
    message->FUN_00424690("screenName", name);
    message->FUN_00424580("searchType", searchType);
    message->FUN_00424580("retrieveUserIds", retrieve != 0);
    if (chunkSize > 0)
        message->FUN_00424580("chunkSize", chunkSize);
}


