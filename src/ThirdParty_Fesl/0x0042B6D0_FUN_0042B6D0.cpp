#include <stdio.h>
class FeslObject {
public:
 void FUN_00424690(const char*, const char*);
 void FUN_00424580(unsigned, unsigned);
};
namespace Fesl {
class FeslDate {
public:
 virtual ~FeslDate();
 virtual void vf04();
 virtual void vf08();
 virtual void vf0C(char*, unsigned);
 virtual void vf10();
 virtual void vf14();
 virtual void vf18();
};
}
// Adds entitlement and date fields to an Fesl object.
// FUNCTION: 0x0042B6D0
void __stdcall FUN_0042B6D0(FeslObject* obj, __int64 userId, bool master, const char* id, const char* tag, bool global, const char* status, const char* group, const char* catalog, const char* product, Fesl::FeslDate* start, Fesl::FeslDate* end) {
 struct Buffer { int data[8]; } buf;
 char* text = (char*)&buf;
 if (id && *id) obj->FUN_00424690("entitlementId", id);
 if (tag && *tag) obj->FUN_00424690("entitlementTag", tag);
 if (userId) {
  if (master) { sprintf(text, "%I64d", userId); obj->FUN_00424690("masterUserId", text); }
  else { sprintf(text, "%I64d", userId); obj->FUN_00424690("userId", text); }
 }
 obj->FUN_00424580((unsigned)"global", global != 0);
 if (status && *status) obj->FUN_00424690("status", status);
 if (group && *group) obj->FUN_00424690("groupName", group);
 if (catalog && *catalog) obj->FUN_00424690("productCatalog", catalog);
 if (product && *product) obj->FUN_00424690("productId", product);
 if (start) { text[0]=0; start->vf0C(text,25); obj->FUN_00424690("grantStartDate",text); }
 if (end) { text[0]=0; end->vf0C(text,25); obj->FUN_00424690("grantEndDate",text); }
}

