#pragma once
// The account-creation parameter block FESL fills for OnlineFeatures::CreateAccount
// (0x0048BD00), read from the exe (no RTTI, no library name). Size 0x340: the
// callers 0x00433A90 and 0x00436800 reserve `sub esp, 0x340` for one, and
// 0x00435070 allocates one. Every text is a fixed buffer filled with strncpy of
// its full length (0x004313C0, 0x004314F0); the date at +0x148 is a FeslDate
// (constructor 0x0041D4F0 called at 0x00431359). The destructor is implicit:
// 0x004314E0 stores FeslDate's vftable at +0x148, and the stack temporaries in
// 0x00433A90 and 0x00436800 are left without a call. Member roles come from the
// one caller of the eight-argument constructor (names INFERRED).
#include "Fesl/FeslDate.h"
#include <stddef.h>
#include <string.h>

namespace Fesl
{
class FeslUnknown_00431350
{
  public:
    FeslUnknown_00431350(); // 0x00431350
    // 0x004313C0 (ret 0x20): null texts and date are skipped.
    FeslUnknown_00431350(const char *newName, const char *newPassword, const FeslDate *newBirthDate,
                         const char *newText128, const char *newCountry, const char *newTextA0, char newFlag33C,
                         char newFlag33D);
    ~FeslUnknown_00431350();                                            // 0x004314E0
    FeslUnknown_00431350 &operator=(const FeslUnknown_00431350 &other); // 0x004314F0
    void SetLanguage(const char *text);                                 // 0x004316E0: strncpy into +0x124

    char name[0x80];     // +0x000
    char password[0x20]; // +0x080
    char textA0[0x80];   // +0x0A0
    char country[4];     // +0x120
    char language[4];    // +0x124
    char text128[0x20];  // +0x128
    FeslDate birthDate;  // +0x148
    char text150[0x33];  // +0x150
    char text183[0x33];  // +0x183
    char text1B6[0x80];  // +0x1B6
    char text236[0x80];  // +0x236
    char text2B6[0x40];  // +0x2B6
    char text2F6[0x40];  // +0x2F6
    int unk338;          // +0x338: 1 after construction
    char flag33C;        // +0x33C
    char flag33D;        // +0x33D
};
} // namespace Fesl

typedef char
    Fesl__FeslUnknown_00431350_off_birthDate[offsetof(Fesl::FeslUnknown_00431350, birthDate) == 0x148 ? 1 : -1];
typedef char Fesl__FeslUnknown_00431350_off_unk338[offsetof(Fesl::FeslUnknown_00431350, unk338) == 0x338 ? 1 : -1];
typedef char Fesl__FeslUnknown_00431350_size[sizeof(Fesl::FeslUnknown_00431350) == 0x340 ? 1 : -1];
