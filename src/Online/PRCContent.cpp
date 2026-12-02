#include "PRCContent.h"
#include "PRCInstalledContent.h"
#include "AddInRecord.h"

// Next unique content identifier (PRCContent::s_nextId in the executable).
extern int DAT_00C2B2E4;

// FUNCTION: 0x004A98E0
PRCContent::PRCContent() : a58(0), a68(0), a78(false), a88(false), a98(false), aA8(ECBase::ECString())
{
    AddNamedMember(L"UniqueId", &a58);
    AddNamedMember(L"DirtyFlags", &a68);
    AddNamedMember(L"DetailsViewed", &a78);
    AddNamedMember(L"BioWareContent", &a88);
    AddNamedMember(L"MeetsRequirements", &a98);
    AddNamedMember(L"GameVersion", &aA8);
    a58.Set(DAT_00C2B2E4++);
    a68.Set(3);
    a78.Set(false);
}

// FUNCTION: 0x004A9D20
PRCContent::~PRCContent()
{
}

// FUNCTION: 0x004ACB90
PRCInstalledContent::PRCInstalledContent(AddInRecord &record)
    : aD0(ECBase::ECString()), microContentId(ECBase::ECString()), status(false), hadAuthenticationFailures(false),
      requiresAuthorization(false), authorized(false), a160(ECBase::ECString()), a188(ECBase::ECString()),
      a1B0(ECBase::ECString()), a1D8(ECBase::ECString()), a200(ECBase::ECString()), a228(ECBase::ECString()),
      a250(ECBase::ECString()), a278(ECBase::ECDynArray<int>(0)), a294(ECBase::ECDynArray<ECBase::ECString>(0)),
      a2B0(ECBase::ECDynArray<ECBase::ECString>(0)), a2CC(false)
{
    AddNamedMember(L"Name", &aD0);
    AddNamedMember(L"MicroContentID", &aD0);
    AddNamedMember(L"Status", &status);
    AddNamedMember(L"HadAuthenticationFailures", &hadAuthenticationFailures);
    AddNamedMember(L"RequiresAuthorization", &requiresAuthorization);
    AddNamedMember(L"Authorized", &authorized);
    AddNamedMember(L"ReleaseDate", &a160);
    AddNamedMember(L"Version", &a188);
    AddNamedMember(L"Publisher", &a1B0);
    AddNamedMember(L"Rating", &a1D8);
    AddNamedMember(L"RatingDescription", &a200);
    AddNamedMember(L"Description", &a228);
    AddNamedMember(L"Image", &a250);
    AddNamedMember(L"PreRequisites", &a278);
    AddNamedMember(L"PreRequisiteMicroContentIDs", &a294);
    AddNamedMember(L"PreRequisiteTitles", &a2B0);
    AddNamedMember(L"UpdateAvailable", &a2CC);

    *aD0.GetValueAddress() = record.w38;
    *microContentId.GetValueAddress() = record.w1c;
    bool *flag = status.GetValueAddress();
    *flag = record.field15d;
    *a160.GetValueAddress() = record.we0;
    *a188.GetValueAddress() = record.wfc;
    *a1B0.GetValueAddress() = record.w134;
    *a1D8.GetValueAddress() = record.w8c;
    *a200.GetValueAddress() = record.wa8;
    *a228.GetValueAddress() = record.w54;
    *a250.GetValueAddress() = record.w70;
    flag = a88.GetValueAddress();
    *flag = record.b15c;
    hadAuthenticationFailures.Set(record.b160);
    flag = a98.GetValueAddress();
    *flag = record.unk177;
    requiresAuthorization.Set(record.b15e);
    authorized.Set(record.b15f);
    aA8.Set(record.w118);
    a78.Set(record.b174);
    a2CC.Set(false);
    for (unsigned int i = 0; i < record.v294.size(); ++i)
    {
        a278.GetValueAddress()->push_back(record.v294[i].unk1c);
        a294.GetValueAddress()->push_back(record.v294[i].w00);
        a2B0.GetValueAddress()->push_back(record.v294[i].w24);
    }
    aD0.NotifyObservers();
    microContentId.NotifyObservers();
    status.NotifyObservers();
    a160.NotifyObservers();
    a188.NotifyObservers();
    a1B0.NotifyObservers();
    a1D8.NotifyObservers();
    a200.NotifyObservers();
    a228.NotifyObservers();
    a250.NotifyObservers();
    a88.NotifyObservers();
    a278.NotifyObservers();
    a294.NotifyObservers();
    a2B0.NotifyObservers();
    a98.NotifyObservers();
}
