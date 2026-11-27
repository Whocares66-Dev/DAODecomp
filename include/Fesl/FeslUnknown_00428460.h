#pragma once
// Provisional FESL Account ("acct") service class (no RTTI; constructed by
// 0x0042B8B0 with size 0xC: primary vftable 0x00AE41E8 at +0 with 37 slots,
// secondary base at +4 with vftable + int unk8 at +8; scalar deleting
// destructor 0x0042B840 at slot 2).
#include "Fesl/FeslUnknown_00421660.h"
#include <stddef.h>

namespace Fesl {

class FeslUnknown_0041F960;
class FeslDate;

class FeslUnknown_00428460 : public FeslUnknown_00431180,
                             public FeslUnknown_00421660 {
public:
  explicit FeslUnknown_00428460(FeslUnknown_0042F830 *hub);
  void FUN_004216B0(); // 0x004216B0
  virtual int vf00();  // slot 0, 0x00428460
  virtual LegacyCommand *
  vf04(FeslUnknown_0041F960 *fields); // slot 1, 0x0042A3F0
  virtual __forceinline ~FeslUnknown_00428460() {
  } // slot 2, 0x0042B840 (scalar deleting)
  virtual void vf0C(FeslUnknown_0041F960 *txn, const char *password,
                    const char *newPassword,
                    char encrypted); // slot 3, 0x0042A3A0 -> slot 31
  virtual void vf10();               // slot 4, 0x0042A3B0
  virtual void vf14(FeslUnknown_0041F960 *fields, const char *nuid,
                    const char *password, char optin, char third,
                    const char *email, FeslDate *dob, const char *first,
                    const char *last, int gender, const char *street,
                    const char *street2, const char *city, const char *state,
                    const char *zip, const char *country,
                    const char *language); // slot 5, 0x0042A3C0 -> slot 34
  virtual void vf18(FeslUnknown_0041F960 *fields,
                    char *param2); // slot 6, 0x0042AAB0
  virtual void vf1C(FeslUnknown_0041F960 *fields,
                    char *countryCode); // slot 7, 0x0042A7C0
  virtual void vf20(FeslUnknown_0041F960 *fields, int expires,
                    char **attributes, unsigned count); // slot 8, 0x0042A810
  virtual void vf24(FeslUnknown_0041F960 *fields, unsigned *ids, unsigned count,
                    const char **names,
                    unsigned nameCount); // slot 9, 0x0042B560
  virtual void vf28(FeslUnknown_0041F960 *fields, __int64 *ids, unsigned nids,
                    const char **names, unsigned nnames, __int64 *xuids,
                    unsigned nxuids); // slot 10, 0x0042A3D0 -> slot 35
  virtual void vf2C(FeslUnknown_0041F960 *fields); // slot 11, 0x0042B360
  virtual void vf30(FeslUnknown_0041F960 *fields, const char *name,
                    int searchType, char retrieve,
                    int chunkSize);                // slot 12, 0x0042B1B0
  virtual void vf34(FeslUnknown_0041F960 *fields); // slot 13, 0x0042B330
  virtual void vf38(FeslUnknown_0041F960 *fields); // slot 14, 0x0042ACA0
  virtual void vf3C(FeslUnknown_0041F960 *fields, __int64 userId, bool master,
                    const char *id, const char *tag, bool global,
                    const char *status, const char *group, const char *catalog,
                    const char *product, FeslDate *start,
                    FeslDate *end); // slot 15, 0x0042E8D0
  virtual void vf40(FeslUnknown_0041F960 *fields, __int64 userId, bool master,
                    const char *id, const char *tag, bool global,
                    const char *status, const char *group, const char *catalog,
                    const char *product, FeslDate *start,
                    FeslDate *end); // slot 16, 0x0042E950
  virtual void vf44(FeslUnknown_0041F960 *fields, const char *key,
                    const char *productId); // slot 17, 0x0042B2D0
  virtual void vf48(FeslUnknown_0041F960 *fields, const char *nuid,
                    const char *password, char encrypted, const char *info,
                    const char *tos); // slot 18, 0x0042A4A0
  virtual void vf4C(FeslUnknown_0041F960 *fields,
                    const char *name); // slot 19, 0x0042A9F0
  virtual void vf50(FeslUnknown_0041F960 *fields, const char *nuid,
                    const char *password, bool globalOptin,
                    bool thirdPartyOptin, const char *parentalEmail,
                    const FeslDate *dob, const char *firstName,
                    const char *lastName, int gender, const char *street,
                    const char *street2, const char *city, const char *state,
                    const char *zipCode, const char *country,
                    const char *language,
                    const char *tosVersion); // slot 20, 0x0042A550
  virtual void vf54(FeslUnknown_0041F960 *fields,
                    char *name); // slot 21, 0x0042A710
  virtual void vf58(FeslUnknown_0041F960 *fields,
                    char *param2);                 // slot 22, 0x0042A750
  virtual void vf5C(FeslUnknown_0041F960 *fields); // slot 23, 0x0042A790
  virtual void vf60(FeslUnknown_0041F960 *fields, const char *name,
                    const char **keywords, int count,
                    int maxSuggestions);           // slot 24, 0x0042A8D0
  virtual void vf64(FeslUnknown_0041F960 *fields); // slot 25, 0x0042A380
  virtual void vf68(FeslUnknown_0041F960 *fields, const char *unused,
                    const char *tosVersion,
                    const char *macAddr); // slot 26, 0x0042ACD0
  virtual void vf6C(FeslUnknown_0041F960 *fields, int unused, const char *nuid,
                    const char *password, char globalOptin,
                    char thirdPartyOptin, const char *parentalEmail,
                    const FeslDate *dob, const char *firstName,
                    const char *lastName, int gender, const char *street,
                    const char *street2, const char *city, const char *state,
                    const char *zipCode, const char *country,
                    const char *language,
                    const char *tosVersion); // slot 27, 0x0042AD40
  virtual void vf70(FeslUnknown_0041F960 *fields, const unsigned char *a, int b,
                    const char *c,
                    const char *d); // slot 28, 0x0042AF00
  virtual void vf74(FeslUnknown_0041F960 *fields, unsigned char *ticket,
                    int count, const char *nuid, const char *password,
                    char globalOptin, char thirdPartyOptin,
                    const char *parentalEmail, FeslDate *dob,
                    const char *firstName, const char *lastName, int gender,
                    const char *street, const char *street2, const char *city,
                    const char *state, const char *zipCode, const char *country,
                    const char *language,
                    const char *tosVersion); // slot 29, 0x0042AF80
  virtual void vf78(FeslUnknown_0041F960 *fields, const unsigned char *a,
                    int b); // slot 30, 0x0042B160
  virtual void vf7C(FeslUnknown_0041F960 *fields, const char *password,
                    const char *newPassword,
                    char encrypted);               // slot 31, 0x0042A980
  virtual void vf80(FeslUnknown_0041F960 *fields); // slot 32, 0x0042AA30
  virtual void vf84(FeslUnknown_0041F960 *fields, char *nuid,
                    char *password); // slot 33, 0x0042AA60
  virtual void vf88(FeslUnknown_0041F960 *fields, const char *nuid,
                    const char *password, char optin, char third,
                    const char *email, FeslDate *dob, const char *first,
                    const char *last, int gender, const char *street,
                    const char *street2, const char *city, const char *state,
                    const char *zip, const char *country,
                    const char *language); // slot 34, 0x0042AAF0
  virtual void vf8C(FeslUnknown_0041F960 *fields, __int64 *ids, unsigned nids,
                    const char **names, unsigned nnames, __int64 *xuids,
                    unsigned nxuids); // slot 35, 0x0042B390
  virtual void vf90(FeslUnknown_0041F960 *fields, const char *nuid,
                    const char *password, const char *encrypted,
                    const char *key,
                    const char *product); // slot 36, 0x0042B230

private:
  void FUN_0042B6D0(FeslUnknown_0041F960 *fields, __int64 userId, bool master,
                    const char *id, const char *tag, bool global,
                    const char *status, const char *group, const char *catalog,
                    const char *product, FeslDate *start,
                    FeslDate *end); // 0x0042B6D0
};

typedef char Fesl__FeslUnknown_00428460_size[sizeof(FeslUnknown_00428460) == 0xC
                                                 ? 1
                                                 : -1];

} // namespace Fesl
