#pragma once
// Provisional FESL Account ("acct") service class (no RTTI; constructed by
// 0x0042B8B0 with size 0xC: primary vftable 0x00AE41E8 at +0 with 37 slots,
// secondary base at +4 with vftable + int unk8 at +8; scalar deleting
// destructor 0x0042B840 at slot 2).
#include "Fesl/HubService.h"

namespace Fesl
{

class FeslDate;
struct UserIdLookup;
struct UserNameLookup;

class AccountService : public TxnService, public HubService
{
  public:
    explicit AccountService(::ServiceHubImpl *hub);
    void FUN_004216B0();                            // 0x004216B0
    virtual ::TransactorImpl *vf00();               // slot 0, 0x00428460
    virtual LegacyCommand *vf04(TxnPacket *fields); // slot 1, 0x0042A3F0
    // slot 2, 0x0042B840 (implicit scalar deleting destructor)
    virtual void vf0C(TxnPacket *txn, const char *password, const char *newPassword,
                      char encrypted);    // slot 3, 0x0042A3A0 -> slot 31
    virtual void vf10(TxnPacket *fields); // slot 4, 0x0042A3B0 -> slot 32
    virtual void vf14(TxnPacket *fields, const char *nuid, const char *password, char optin, char third,
                      const char *email, FeslDate *dob, const char *first, const char *last, int gender,
                      const char *street, const char *street2, const char *city, const char *state, const char *zip,
                      const char *country,
                      const char *language); // slot 5, 0x0042A3C0 -> slot 34
    virtual void NuGetPersonas(TxnPacket *fields,
                               char *param2); // slot 6, 0x0042AAB0
    virtual void NuGetTos(TxnPacket *fields,
                          const char *countryCode); // slot 7, 0x0042A7C0
    virtual void NuCreateEncryptedToken(TxnPacket *fields, int expires, char **attributes,
                                        unsigned count); // slot 8, 0x0042A810
    virtual void NuLookupUserInfoByNamespace(TxnPacket *fields, const UserIdLookup *ids, unsigned count,
                                             const UserNameLookup *names,
                                             unsigned nameCount); // slot 9, 0x0042B560
    virtual void vf28(TxnPacket *fields, __int64 *ids, unsigned nids, const char **names, unsigned nnames,
                      __int64 *xuids,
                      unsigned nxuids);           // slot 10, 0x0042A3D0 -> slot 35
    virtual void GetLockerURL(TxnPacket *fields); // slot 11, 0x0042B360
    virtual void NuSearchOwners(TxnPacket *fields, const char *name, int searchType, char retrieve,
                                int chunkSize);        // slot 12, 0x0042B1B0
    virtual void GetTelemetryToken(TxnPacket *fields); // slot 13, 0x0042B330
    virtual void GameSpyPreAuth(TxnPacket *fields);    // slot 14, 0x0042ACA0
    virtual void NuGetEntitlements(TxnPacket *fields, __int64 userId, bool master, const char *id, const char *tag,
                                   bool global, const char *status, const char *group, const char *catalog,
                                   const char *product, FeslDate *start,
                                   FeslDate *end); // slot 15, 0x0042E8D0
    virtual void NuGetEntitlementCount(TxnPacket *fields, __int64 userId, bool master, const char *id, const char *tag,
                                       bool global, const char *status, const char *group, const char *catalog,
                                       const char *product, FeslDate *start,
                                       FeslDate *end); // slot 16, 0x0042E950
    virtual void NuEntitleUser(TxnPacket *fields, const char *key,
                               const char *productId); // slot 17, 0x0042B2D0
    virtual void NuLogin(TxnPacket *fields, const char *nuid, const char *password, char encrypted, const char *info,
                         const char *tos); // slot 18, 0x0042A4A0
    virtual void NuLoginPersona(TxnPacket *fields,
                                const char *name); // slot 19, 0x0042A9F0
    virtual void NuAddAccount(TxnPacket *fields, const char *nuid, const char *password, bool globalOptin,
                              bool thirdPartyOptin, const char *parentalEmail, const FeslDate *dob,
                              const char *firstName, const char *lastName, int gender, const char *street,
                              const char *street2, const char *city, const char *state, const char *zipCode,
                              const char *country, const char *language,
                              const char *tosVersion); // slot 20, 0x0042A550
    virtual void NuAddPersona(TxnPacket *fields,
                              const char *name); // slot 21, 0x0042A710
    virtual void NuDisablePersona(TxnPacket *fields,
                                  const char *param2); // slot 22, 0x0042A750
    virtual void GetCountryList(TxnPacket *fields);    // slot 23, 0x0042A790
    virtual void NuSuggestPersonas(TxnPacket *fields, const char *name, const char *const *keywords, int count,
                                   int maxSuggestions); // slot 24, 0x0042A8D0
    virtual void vf64(TxnPacket *fields);               // slot 25, 0x0042A380
    virtual void NuXBL360Login(TxnPacket *fields, const char *unused, const char *tosVersion,
                               const char *macAddr); // slot 26, 0x0042ACD0
    virtual void NuXBL360AddAccount(TxnPacket *fields, int unused, const char *nuid, const char *password,
                                    char globalOptin, char thirdPartyOptin, const char *parentalEmail,
                                    const FeslDate *dob, const char *firstName, const char *lastName, int gender,
                                    const char *street, const char *street2, const char *city, const char *state,
                                    const char *zipCode, const char *country, const char *language,
                                    const char *tosVersion); // slot 27, 0x0042AD40
    virtual void NuPS3Login(TxnPacket *fields, const unsigned char *a, int b, const char *c,
                            const char *d); // slot 28, 0x0042AF00
    virtual void NuPS3AddAccount(TxnPacket *fields, unsigned char *ticket, int count, const char *nuid,
                                 const char *password, char globalOptin, char thirdPartyOptin,
                                 const char *parentalEmail, FeslDate *dob, const char *firstName, const char *lastName,
                                 int gender, const char *street, const char *street2, const char *city,
                                 const char *state, const char *zipCode, const char *country, const char *language,
                                 const char *tosVersion); // slot 29, 0x0042AF80
    virtual void NuGetAccountByPS3Ticket(TxnPacket *fields, const unsigned char *a,
                                         int b); // slot 30, 0x0042B160
    virtual void NuUpdatePassword(TxnPacket *fields, const char *password, const char *newPassword,
                                  char encrypted); // slot 31, 0x0042A980
    virtual void NuGetAccount(TxnPacket *fields);  // slot 32, 0x0042AA30
    virtual void NuGetAccountByNuid(TxnPacket *fields, char *nuid,
                                    char *password); // slot 33, 0x0042AA60
    virtual void NuUpdateAccount(TxnPacket *fields, const char *nuid, const char *password, char optin, char third,
                                 const char *email, FeslDate *dob, const char *first, const char *last, int gender,
                                 const char *street, const char *street2, const char *city, const char *state,
                                 const char *zip, const char *country,
                                 const char *language); // slot 34, 0x0042AAF0
    virtual void NuLookupUserInfo(TxnPacket *fields, __int64 *ids, unsigned nids, const char **names, unsigned nnames,
                                  __int64 *xuids,
                                  unsigned nxuids); // slot 35, 0x0042B390
    virtual void NuEntitleGame(TxnPacket *fields, const char *nuid, const char *password, const char *encrypted,
                               const char *key,
                               const char *product); // slot 36, 0x0042B230

  private:
    void FUN_0042B6D0(TxnPacket *fields, __int64 userId, bool master, const char *id, const char *tag, bool global,
                      const char *status, const char *group, const char *catalog, const char *product, FeslDate *start,
                      FeslDate *end); // 0x0042B6D0
};

} // namespace Fesl
