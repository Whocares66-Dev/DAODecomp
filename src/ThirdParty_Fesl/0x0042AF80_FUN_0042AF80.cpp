class FeslBuf { public: void Reset(); };
class FeslObject : public FeslBuf { public: char pad[0x18]; int unk18; void FUN_00424580(const char*, int); void FUN_00424690(const char*, const char*); void FUN_004247C0(const char*, unsigned char*, int); };
extern const char* DAT_00BF158C;
struct FeslDate { int unk0; signed char month, day; short year; };
// Builds an account creation request from the supplied fields.
// FUNCTION: 0x0042AF80
void __stdcall FUN_0042AF80(FeslObject* obj, unsigned char* ticket, int count, const char* nuid, const char* password, char globalOptin, char thirdPartyOptin, const char* parentalEmail, FeslDate* dob, const char* firstName, const char* lastName, int gender, const char* street, const char* street2, const char* city, const char* state, const char* zipCode, const char* country, const char* language, const char* tosVersion) {
 const char* txn = DAT_00BF158C;
 obj->Reset();
 obj->unk18 = 0x61636374;
 obj->FUN_00424690("TXN", txn);
 obj->FUN_004247C0("ticket", ticket, count);
 obj->FUN_00424690("nuid", nuid);
 obj->FUN_00424690("password", password);
 obj->FUN_00424580("globalOptin", globalOptin != 0);
 obj->FUN_00424580("thirdPartyOptin", thirdPartyOptin != 0);
 if (parentalEmail) obj->FUN_00424690("parentalEmail", parentalEmail);
 obj->FUN_00424580("DOBDay", dob->day);
 obj->FUN_00424580("DOBMonth", dob->month);
 obj->FUN_00424580("DOBYear", dob->year);
 if (firstName) obj->FUN_00424690("first_Name", firstName);
 if (lastName) obj->FUN_00424690("last_Name", lastName);
 if (gender == 3) obj->FUN_00424690("gender", "M");
 else if (gender == 2) obj->FUN_00424690("gender", "F");
 if (street) obj->FUN_00424690("street", street);
 if (street2) obj->FUN_00424690("street2", street2);
 if (city) obj->FUN_00424690("city", city);
 if (state) obj->FUN_00424690("state", state);
 if (zipCode) obj->FUN_00424690("zipCode", zipCode);
 if (country) obj->FUN_00424690("country", country);
 if (language) obj->FUN_00424690("language", language);
 if (tosVersion) obj->FUN_00424690("tosVersion", tosVersion);
}
