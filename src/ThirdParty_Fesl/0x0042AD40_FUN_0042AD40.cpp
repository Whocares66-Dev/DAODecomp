// Candidate for 0x0042AD40 FUN_0042AD40. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

struct FeslBuf {
    void Reset();
};

struct FeslObject : FeslBuf {
    char pad0[0x18];
    int unk18;
    void FUN_00424580(const char* key, int value);
    void FUN_00424690(const char* key, const char* value);
};

struct DOB {
    int unk0;
    char month;
    char day;
    short year;
};

extern const char* DAT_00bf1574;

// FUNCTION: 0x0042AD40
void __stdcall FUN_0042AD40(
    FeslObject* obj,
    int unused,
    const char* nuid,
    const char* password,
    char globalOptin,
    char thirdPartyOptin,
    const char* parentalEmail,
    const DOB* dob,
    const char* firstName,
    const char* lastName,
    int gender,
    const char* street,
    const char* street2,
    const char* city,
    const char* state,
    const char* zipCode,
    const char* country,
    const char* language,
    const char* tosVersion)
{
    const char* txn = DAT_00bf1574;
    obj->Reset();
    obj->unk18 = 0x61636374;
    obj->FUN_00424690("TXN", txn);
    obj->FUN_00424690("nuid", nuid);
    obj->FUN_00424690("password", password);
    obj->FUN_00424580("globalOptin", globalOptin != 0);
    obj->FUN_00424580("thirdPartyOptin", thirdPartyOptin != 0);
    if (parentalEmail) {
        obj->FUN_00424690("parentalEmail", parentalEmail);
    }
    obj->FUN_00424580("DOBDay", dob->day);
    obj->FUN_00424580("DOBMonth", dob->month);
    obj->FUN_00424580("DOBYear", dob->year);
    if (firstName) {
        obj->FUN_00424690("first_Name", firstName);
    }
    if (lastName) {
        obj->FUN_00424690("last_Name", lastName);
    }
    if (gender == 3) {
        obj->FUN_00424690("gender", "M");
    } else if (gender == 2) {
        obj->FUN_00424690("gender", "F");
    }
    if (street) {
        obj->FUN_00424690("street", street);
    }
    if (street2) {
        obj->FUN_00424690("street2", street2);
    }
    if (city) {
        obj->FUN_00424690("city", city);
    }
    if (state) {
        obj->FUN_00424690("state", state);
    }
    if (zipCode) {
        obj->FUN_00424690("zipCode", zipCode);
    }
    if (country) {
        obj->FUN_00424690("country", country);
    }
    if (language) {
        obj->FUN_00424690("language", language);
    }
    if (tosVersion) {
        obj->FUN_00424690("tosVersion", tosVersion);
    }
}
