#include <stdio.h>
#include <string.h>
class TagFieldOwner { public: int FUN_0041FC40(const char*); };
namespace DirtySDK { int TagFieldGetString(int, char*, int, const char*); int TagFieldGetNumber(int, int); }
__forceinline bool ReadString(TagFieldOwner* owner, const char* key, char* out, int length) {
 int value = owner->FUN_0041FC40(key);
 if (value) { DirtySDK::TagFieldGetString(value, out, length, ""); return true; }
 out[0] = 0; return false;
}
__forceinline int ReadNumber(TagFieldOwner* owner, const char* key, int def) {
 int value = owner->FUN_0041FC40(key);
 return value ? DirtySDK::TagFieldGetNumber(value, def) : def;
}
struct Country { char description[128]; char iso[4]; int age; int registrationAge; bool emails; bool FUN_00421B90(TagFieldOwner*, int); };
// Reads country fields from a tag field owner.
// FUNCTION: 0x00421B90
bool Country::FUN_00421B90(TagFieldOwner* owner, int index) {
 struct { int data[16]; } buffer;
 char* key = (char*)&buffer;
 key[0] = 0; memset(key + 1, 0, 63);
 sprintf(key, "countryList.%d.description", index);
 if (!ReadString(owner, key, description, 128)) return false;
 sprintf(key, "countryList.%d.ISOCode", index);
 ReadString(owner, key, iso, 4);
 sprintf(key, "countryList.%d.parentalControlAgeLimit", index);
 age = ReadNumber(owner, key, 18);
 sprintf(key, "countryList.%d.registrationAgeLimit", index);
 registrationAge = ReadNumber(owner, key, 13);
 sprintf(key, "countryList.%d.allowEmailsDefaultValue", index);
 emails = ReadNumber(owner, key, 0) != 0;
 return true;
}
