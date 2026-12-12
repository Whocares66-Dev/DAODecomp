#pragma once
// Drafted by tools/gen_headers.py for Fesl::ConnectionListener: verify and fix;
// every line is from what matched files prove. sizeof 0x4 (structs.csv /
// matched files), 27 virtual slots own, 0 overrides.
#include <stddef.h>
#include "Fesl/FieldError.h"

namespace Fesl
{
class CountryTable;
class TextList;
class AccountInfo;
class NameRequest;
struct SessionNames;
class ConnectionListener
{
  public:
    virtual void vf00(int a, int b) = 0;              // new slot 0, 0x008E17D6
    virtual void OnLoginSuccess(SessionNames *names) = 0; // new slot 1, 0x008E17D6
    virtual void vf08() = 0;                          // new slot 2, 0x008E17D6
    virtual void OnAuthNotReady() = 0;                // new slot 3, 0x008E17D6
    virtual void OnConnectionClosed() = 0;            // new slot 4, 0x008E17D6
    virtual void OnDisconnected(int errorCode) = 0;   // new slot 5, 0x008E17D6
    virtual void vf18(int error) = 0;                 // new slot 6, 0x008E17D6
    virtual void OnConnectionLost(int code) = 0;      // new slot 7, 0x008E17D6
    virtual void OnTermsOfServiceError(int code) = 0; // new slot 8, 0x008E17D6
    virtual void OnLoginFailed(int code, int count, const FieldError *errors) = 0; // new slot 9, 0x008E17D6
    virtual void OnPersonaListFailed(int errorCode) = 0;       // new slot 10, 0x008E17D6
    virtual void OnAuthFailed(int code, int count, const FieldError *errors) = 0; // new slot 11, 0x008E17D6
    virtual void OnLoginError(int code) = 0;                   // new slot 12, 0x008E17D6
    virtual void vf34(int code) = 0;                           // new slot 13, 0x008E17D6
    virtual void OnConnected() = 0;                            // new slot 14, 0x008E17D6
    virtual void OnStoreAvailable() = 0;                       // new slot 15, 0x008E17D6
    virtual void OnCountryListReceived(CountryTable *countryList) = 0; // new slot 16, 0x008E17D6
    virtual void OnTermsOfServiceReceived(char *text) = 0;     // new slot 17, 0x008E17D6
    virtual void OnAccountCreated(AccountInfo *account) = 0;   // new slot 18, 0x008E17D6
    virtual void vf4C(AccountInfo *account) = 0;               // new slot 19, 0x008E17D6
    virtual void vf50() = 0;                                   // new slot 20, 0x008E17D6
    virtual void vf54(int value) = 0;                          // new slot 21, 0x008E17D6
    virtual void OnPersonaListReceived(TextList *personaList) = 0; // new slot 22, 0x008E17D6
    virtual void OnPersonaNameSuggested(TextList *suggestions, NameRequest *request) = 0; // new slot 23, 0x008E17D6
    virtual void vf60(int a, int b, int c) = 0;        // new slot 24, 0x008E17D6
    virtual void vf64(int a, int b, int c, int d) = 0; // new slot 25, 0x008E17D6
    // Inline (~OnlineFeatures 0x0048CE60 stores the vftable itself); out-of-line copy 0x00474050
    // for OnlineFeatures' constructor unwinding, scalar deleting destructor 0x00474060.
    virtual ~ConnectionListener() // new slot 26
    {
    }
};
} // namespace Fesl
