// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR- /DEASTL_USER_DEFINED_ALLOCATOR
#include "Fesl/TitleParametersImpl.h"
#include "Fesl/AllocatorImpl.h"
#include "Fesl/AccountInfo.h"
#include "Fesl/ConnectionManagerImpl.h"
#include "Fesl/ConnectionSession.h"
#include "Fesl/CountryTable.h"
#include "Fesl/TextList.h"
#include <time.h>
#include <string.h>

static __forceinline void CopyText(char *destination, const char *source, size_t size)
{
    if (!source)
        *destination = 0;
    else
        strncpy(destination, source, size);
}

// FUNCTION: 0x00431350
Fesl::AccountInfo::AccountInfo()
{
    flag33C = 0;
    flag33D = 0;
    name[0] = 0;
    password[0] = 0;
    textA0[0] = 0;
    country[0] = 0;
    language[0] = 0;
    text128[0] = 0;
    text150[0] = 0;
    text183[0] = 0;
    text1B6[0] = 0;
    text236[0] = 0;
    text2B6[0] = 0;
    text2F6[0] = 0;
    accountVersion = 1;
}

// FUNCTION: 0x004313C0
Fesl::AccountInfo::AccountInfo(const char *newName, const char *newPassword, const FeslDate *newBirthDate,
                               const char *newText128, const char *newCountry, const char *newTextA0, char newFlag33C,
                               char newFlag33D)
{
    flag33C = newFlag33C;
    flag33D = newFlag33D;
    name[0] = 0;
    password[0] = 0;
    textA0[0] = 0;
    country[0] = 0;
    language[0] = 0;
    text128[0] = 0;
    if (newName)
        strncpy(name, newName, sizeof(name));
    if (newPassword)
        strncpy(password, newPassword, sizeof(password));
    if (newTextA0)
        strncpy(textA0, newTextA0, sizeof(textA0));
    if (newCountry)
        strncpy(country, newCountry, sizeof(country));
    if (newBirthDate)
        birthDate = *newBirthDate;
    if (newText128)
        strncpy(text128, newText128, sizeof(text128));
    text150[0] = 0;
    text183[0] = 0;
    text1B6[0] = 0;
    text236[0] = 0;
    text2B6[0] = 0;
    text2F6[0] = 0;
    accountVersion = 1;
}

// FUNCTION: 0x004314E0
inline __declspec(noinline) Fesl::AccountInfo::~AccountInfo()
{
}

void EmitAccountInfoDtor(Fesl::AccountInfo *p)
{
    p->~AccountInfo();
}

// FUNCTION: 0x004314F0
Fesl::AccountInfo &Fesl::AccountInfo::operator=(const AccountInfo &other)
{
    CopyText(name, other.name, sizeof(name));
    CopyText(password, other.password, sizeof(password));
    CopyText(textA0, other.textA0, sizeof(textA0));
    CopyText(country, other.country, sizeof(country));
    CopyText(language, other.language, sizeof(language));
    birthDate.SetDate(other.birthDate.month, other.birthDate.day, other.birthDate.year);
    CopyText(text128, other.text128, sizeof(text128));
    flag33C = other.flag33C;
    flag33D = other.flag33D;
    CopyText(text150, other.text150, sizeof(text150));
    CopyText(text183, other.text183, sizeof(text183));
    CopyText(text1B6, other.text1B6, sizeof(text1B6));
    CopyText(text236, other.text236, sizeof(text236));
    CopyText(text2B6, other.text2B6, sizeof(text2B6));
    CopyText(text2F6, other.text2F6, sizeof(text2F6));
    accountVersion = other.accountVersion;
    return *this;
}

// FUNCTION: 0x004316E0
void Fesl::AccountInfo::SetLanguage(const char *text)
{
    CopyText(language, text, sizeof(language));
}

// From src/ThirdParty_Fesl/0x00433A90_FUN_00433A90.cpp
// FUNCTION: 0x00433A90
void Fesl::ConnectionSession::Reset()
{
    *account = Fesl::AccountInfo();
    countries->Clear();
    list04->Clear();
    list08->Clear();
    if (termsOfService != 0)
    {
        Fesl::Allocator::GetInstance()->vf08_Free(termsOfService, 0);
        termsOfService = 0;
    }
    text46C[0] = 0;
    name86C[0] = 0;
}
