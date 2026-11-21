class FeslBuf { public: void Reset(); };
class FeslObject : public FeslBuf { public: char pad[0x18]; int unk18; void FUN_00424580(const char*, unsigned); void FUN_00424690(const char*, const char*); };
struct FeslDate { int unk0; signed char month, day; short year; };
extern const char* DAT_00BF1550;
// Builds an account request with optional personal information.
// FUNCTION: 0x0042AAF0
void __stdcall FUN_0042AAF0(FeslObject* obj, const char* nuid, const char* password, char optin, char third, const char* email, FeslDate* dob, const char* first, const char* last, int gender, const char* street, const char* street2, const char* city, const char* state, const char* zip, const char* country, const char* language) {
 const char* txn = DAT_00BF1550;
 obj->Reset();
 obj->unk18 = 0x61636374;
 obj->FUN_00424690("TXN", txn);
 obj->FUN_00424690("nuid", nuid);
 obj->FUN_00424690("password", password);
 obj->FUN_00424580("globalOptin", optin != 0);
 obj->FUN_00424580("thirdPartyOptin", third != 0);
 if (email) obj->FUN_00424690("parentalEmail", email);
 if (dob) { obj->FUN_00424580("DOBDay", dob->day); obj->FUN_00424580("DOBMonth", dob->month); obj->FUN_00424580("DOBYear", dob->year); }
 if (first) obj->FUN_00424690("first_Name", first);
 if (last) obj->FUN_00424690("last_Name", last);
 if (gender == 3) obj->FUN_00424690("gender", "M"); else if (gender == 2) obj->FUN_00424690("gender", "F");
 if (street) obj->FUN_00424690("street", street);
 if (street2) obj->FUN_00424690("street2", street2);
 if (city) obj->FUN_00424690("city", city);
 if (state) obj->FUN_00424690("state", state);
 if (zip) obj->FUN_00424690("zipCode", zip);
 if (country) obj->FUN_00424690("country", country);
 if (language) obj->FUN_00424690("language", language);
}
