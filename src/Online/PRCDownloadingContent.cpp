#include "PCH/OnlinePCH.h"
#include "PRCDownloadingContent.h"

static __forceinline void RegisterDownloadMember(PRCDownloadingContent *content, ECBase::ECString name,
                                                 SmartData::IAttribute *field)
{
    content->AddNamedMember(name, field);
}

template <> __declspec(noalias) SmartData::Attribute<int>::Attribute(const int &) throw();
// FUNCTION: 0x004A9DE0
PRCDownloadingContent::PRCDownloadingContent(ECBase::ECString *contentId, int status, int percent, int requestId)
    : a0d0(0), a0e0(ECBase::ECString()), a108(0), a118(0), a128(ECBase::ECString()), a150(ECBase::ECString()),
      a178(ECBase::ECString()), a1a0(ECBase::ECString()), a1c8(ECBase::ECString()), a1f0(ECBase::ECString()),
      a218(ECBase::ECString()), a240(0), a250(0)
{
    RegisterDownloadMember(this, L"Name", &a0e0);
    RegisterDownloadMember(this, L"Status", &a108);
    RegisterDownloadMember(this, L"DownloadPercent", &a118);
    RegisterDownloadMember(this, L"DADMRequestId", &a0d0);
    RegisterDownloadMember(this, L"Image", &a128);
    RegisterDownloadMember(this, L"Title", &a150);
    RegisterDownloadMember(this, L"Rating", &a178);
    RegisterDownloadMember(this, L"Publisher", &a1a0);
    RegisterDownloadMember(this, L"ReleaseDate", &a1c8);
    RegisterDownloadMember(this, L"Description", &a1f0);
    RegisterDownloadMember(this, L"FileSize", &a218);
    RegisterDownloadMember(this, L"DownloadFailCount", &a240);
    RegisterDownloadMember(this, L"InstallFailCount", &a250);
    a240.Set(0);
    a250.Set(0);
    *a0e0.GetValueAddress() = *contentId;
    a0e0.NotifyObservers();
    *a108.GetValueAddress() = status;
    a108.NotifyObservers();
    *a118.GetValueAddress() = percent;
    a118.NotifyObservers();
    a0d0.Set(requestId);
    a128.GetValueAddress()->Assign(L"Default_Missing");
    a128.NotifyObservers();
    a150.Set(*contentId);
    a178.GetValueAddress()->Assign(L"Rating Here");
    a178.NotifyObservers();
    a1a0.GetValueAddress()->Assign(L"Publisher Here");
    a1a0.NotifyObservers();
    a1c8.GetValueAddress()->Assign(L"ReleaseDate Here");
    a1c8.NotifyObservers();
    a1f0.GetValueAddress()->Assign(L"Description Here");
    a1f0.NotifyObservers();
    a218.GetValueAddress()->Assign(L"File Size Here");
    a218.NotifyObservers();
    offerInfoLoaded = 0;
}

// FUNCTION: 0x004AA6E0
PRCDownloadingContent::~PRCDownloadingContent()
{
}
