// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR-
#include "Fesl/AccountService.h"
#include "Fesl/LegacyCommand.h"

namespace Fesl
{
extern char g_acctCommandsInitialized;
extern const char *g_acctDomain;
extern LegacyCommand g_acctCmdNuLogin;
extern LegacyCommand g_acctCmdNuAddAccount;
extern LegacyCommand g_acctCmdNuAddPersona;
extern LegacyCommand g_acctCmdNuDisablePersona;
extern LegacyCommand g_acctCmdGetCountryList;
extern LegacyCommand g_acctCmdNuGetTos;
extern LegacyCommand g_acctCmdNuCreateEncryptedToken;
extern LegacyCommand g_acctCmdNuSuggestPersonas;
extern LegacyCommand g_acctCmdNuLoginPersona;
extern LegacyCommand g_acctCmdNuUpdatePassword;
extern LegacyCommand g_acctCmdNuGetAccount;
extern LegacyCommand g_acctCmdNuGetAccountByNuid;
extern LegacyCommand g_acctCmdNuGetAccountByPS3Ticket;
extern LegacyCommand g_acctCmdNuGetPersonas;
extern LegacyCommand g_acctCmdNuUpdateAccount;
extern LegacyCommand g_acctCmdGameSpyPreAuth;
extern LegacyCommand g_acctCmdNuXBL360Login;
extern LegacyCommand g_acctCmdNuXBL360AddAccount;
extern LegacyCommand g_acctCmdNuPS3Login;
extern LegacyCommand g_acctCmdNuPS3AddAccount;
extern LegacyCommand g_acctCmdTransactionException;
extern LegacyCommand g_acctCmdNuLookupUserInfo;
extern LegacyCommand g_acctCmdNuSearchOwners;
extern LegacyCommand g_acctCmdGetTelemetryToken;
extern LegacyCommand g_acctCmdNuGetEntitlements;
extern LegacyCommand g_acctCmdNuGetEntitlementCount;
extern LegacyCommand g_acctCmdNuEntitleGame;
extern LegacyCommand g_acctCmdNuEntitleUser;
extern LegacyCommand g_acctCmdGetLockerURL;
} // namespace Fesl

// FUNCTION: 0x004216B0
void Fesl::AccountService::FUN_004216B0()
{
    if (!g_acctCommandsInitialized)
    {
        g_acctCmdNuLogin.context = g_acctDomain;
        g_acctCmdNuLogin.name = "NuLogin";
        g_acctCmdNuLogin.code = 0;
        g_acctCmdNuAddAccount.context = g_acctDomain;
        g_acctCmdNuAddAccount.name = "NuAddAccount";
        g_acctCmdNuAddAccount.code = 0;
        g_acctCmdNuAddPersona.context = g_acctDomain;
        g_acctCmdNuAddPersona.name = "NuAddPersona";
        g_acctCmdNuAddPersona.code = 0;
        g_acctCmdNuDisablePersona.context = g_acctDomain;
        g_acctCmdNuDisablePersona.name = "NuDisablePersona";
        g_acctCmdNuDisablePersona.code = 0;
        g_acctCmdGetCountryList.context = g_acctDomain;
        g_acctCmdGetCountryList.name = "GetCountryList";
        g_acctCmdGetCountryList.code = 0;
        g_acctCmdNuGetTos.context = g_acctDomain;
        g_acctCmdNuGetTos.name = "NuGetTos";
        g_acctCmdNuGetTos.code = 0;
        g_acctCmdNuCreateEncryptedToken.context = g_acctDomain;
        g_acctCmdNuCreateEncryptedToken.name = "NuCreateEncryptedToken";
        g_acctCmdNuCreateEncryptedToken.code = 0;
        g_acctCmdNuSuggestPersonas.context = g_acctDomain;
        g_acctCmdNuSuggestPersonas.name = "NuSuggestPersonas";
        g_acctCmdNuSuggestPersonas.code = 0;
        g_acctCmdNuLoginPersona.context = g_acctDomain;
        g_acctCmdNuLoginPersona.name = "NuLoginPersona";
        g_acctCmdNuLoginPersona.code = 0;
        g_acctCmdNuUpdatePassword.context = g_acctDomain;
        g_acctCmdNuUpdatePassword.name = "NuUpdatePassword";
        g_acctCmdNuUpdatePassword.code = 0;
        g_acctCmdNuGetAccount.context = g_acctDomain;
        g_acctCmdNuGetAccount.name = "NuGetAccount";
        g_acctCmdNuGetAccount.code = 0;
        g_acctCmdNuGetAccountByNuid.context = g_acctDomain;
        g_acctCmdNuGetAccountByNuid.name = "NuGetAccountByNuid";
        g_acctCmdNuGetAccountByNuid.code = 0;
        g_acctCmdNuGetAccountByPS3Ticket.context = g_acctDomain;
        g_acctCmdNuGetAccountByPS3Ticket.name = "NuGetAccountByPS3Ticket";
        g_acctCmdNuGetAccountByPS3Ticket.code = 0;
        g_acctCmdNuGetPersonas.context = g_acctDomain;
        g_acctCmdNuGetPersonas.name = "NuGetPersonas";
        g_acctCmdNuGetPersonas.code = 0;
        g_acctCmdNuUpdateAccount.context = g_acctDomain;
        g_acctCmdNuUpdateAccount.name = "NuUpdateAccount";
        g_acctCmdNuUpdateAccount.code = 0;
        g_acctCmdGameSpyPreAuth.context = g_acctDomain;
        g_acctCmdGameSpyPreAuth.name = "GameSpyPreAuth";
        g_acctCmdGameSpyPreAuth.code = 0;
        g_acctCmdNuXBL360Login.context = g_acctDomain;
        g_acctCmdNuXBL360Login.name = "NuXBL360Login";
        g_acctCmdNuXBL360Login.code = 0;
        g_acctCmdNuXBL360AddAccount.context = g_acctDomain;
        g_acctCmdNuXBL360AddAccount.name = "NuXBL360AddAccount";
        g_acctCmdNuXBL360AddAccount.code = 0;
        g_acctCmdNuPS3Login.context = g_acctDomain;
        g_acctCmdNuPS3Login.name = "NuPS3Login";
        g_acctCmdNuPS3Login.code = 0;
        g_acctCmdNuPS3AddAccount.context = g_acctDomain;
        g_acctCmdNuPS3AddAccount.name = "NuPS3AddAccount";
        g_acctCmdNuPS3AddAccount.code = 0;
        g_acctCmdTransactionException.context = g_acctDomain;
        g_acctCmdTransactionException.name = "TransactionException";
        g_acctCmdTransactionException.code = 0;
        g_acctCmdNuLookupUserInfo.context = g_acctDomain;
        g_acctCmdNuLookupUserInfo.name = "NuLookupUserInfo";
        g_acctCmdNuLookupUserInfo.code = 0;
        g_acctCmdNuSearchOwners.context = g_acctDomain;
        g_acctCmdNuSearchOwners.name = "NuSearchOwners";
        g_acctCmdNuSearchOwners.code = 0;
        g_acctCmdGetTelemetryToken.context = g_acctDomain;
        g_acctCmdGetTelemetryToken.name = "GetTelemetryToken";
        g_acctCmdGetTelemetryToken.code = 0;
        g_acctCmdNuGetEntitlements.context = g_acctDomain;
        g_acctCmdNuGetEntitlements.name = "NuGetEntitlements";
        g_acctCmdNuGetEntitlements.code = 0;
        g_acctCmdNuGetEntitlementCount.context = g_acctDomain;
        g_acctCmdNuGetEntitlementCount.name = "NuGetEntitlementCount";
        g_acctCmdNuGetEntitlementCount.code = 0;
        g_acctCmdNuEntitleGame.context = g_acctDomain;
        g_acctCmdNuEntitleGame.name = "NuEntitleGame";
        g_acctCmdNuEntitleGame.code = 0;
        g_acctCmdNuEntitleUser.context = g_acctDomain;
        g_acctCmdNuEntitleUser.name = "NuEntitleUser";
        g_acctCmdNuEntitleUser.code = 0;
        g_acctCmdGetLockerURL.context = g_acctDomain;
        g_acctCmdGetLockerURL.name = "GetLockerURL";
        g_acctCmdGetLockerURL.code = 0;
        g_acctCommandsInitialized = 1;
    }
}
