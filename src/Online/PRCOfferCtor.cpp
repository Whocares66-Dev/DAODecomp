#include "PRCOffer.h"
#include "AddInItem.h"

template <> ECBase::ECDynArray<int>::~ECDynArray();
template <> ECBase::ECDynArray<ECBase::ECString>::~ECDynArray();
template <> void std::vector<ECBase::ECString>::push_back(const ECBase::ECString &value);

static __forceinline void RegisterOfferMember(PRCOffer &offer, ECBase::ECString name, SmartData::IAttribute &field)
{
    offer.AddNamedMember(name, &field);
}

// FUNCTION: 0x004AD8E0
PRCOffer::PRCOffer(AddInItem *record)
    : a0D0(ECBase::ECString()), a0F8(ECBase::ECString()), a120(ECBase::ECString()), a148(0), a158(ECBase::ECString()),
      a180(ECBase::ECString()), a1A8(ECBase::ECString()), a1D0(ECBase::ECString()), a1F8(ECBase::ECString()),
      a220(ECBase::ECString()), a248(0), a258(0), a268(ECBase::ECString()), a290(ECBase::ECDynArray<int>(0)),
      a2AC(ECBase::ECDynArray<ECBase::ECString>(0)), a2C8(ECBase::ECDynArray<ECBase::ECString>(0)),
      a2E4(ECBase::ECDynArray<int>(0)), a300(ECBase::ECDynArray<ECBase::ECString>(0)), a31C(false),
      a32C(ECBase::ECString())
{
    RegisterOfferMember(*this, L"ID", a0D0);
    RegisterOfferMember(*this, L"Title", a0F8);
    RegisterOfferMember(*this, L"ReleaseDate", a120);
    RegisterOfferMember(*this, L"Languages", a148);
    RegisterOfferMember(*this, L"Version", a158);
    RegisterOfferMember(*this, L"Publisher", a180);
    RegisterOfferMember(*this, L"Rating", a1A8);
    RegisterOfferMember(*this, L"RatingDescription", a1D0);
    RegisterOfferMember(*this, L"Description", a1F8);
    RegisterOfferMember(*this, L"Image", a220);
    RegisterOfferMember(*this, L"Price", a248);
    RegisterOfferMember(*this, L"PresentationFlags", a258);
    RegisterOfferMember(*this, L"Comments", a268);
    RegisterOfferMember(*this, L"PreRequisites", a290);
    RegisterOfferMember(*this, L"PreRequisiteMicroContentIDs", a2AC);
    RegisterOfferMember(*this, L"PreRequisiteTitles", a2C8);
    // Register the two parallel ID arrays in one full expression.
    RegisterOfferMember(*this, L"PRCIDs", a2E4), RegisterOfferMember(*this, L"PRCMicroContentIDs", a300);
    RegisterOfferMember(*this, L"FileSize", a32C);

    *a0D0.GetValueAddress() = record->w38;
    *a0F8.GetValueAddress() = record->w00;
    *a120.GetValueAddress() = record->wa8;
    {
        unsigned int *p = a148.GetValueAddress();
        *p = record->unk1a0;
    }
    *a158.GetValueAddress() = record->w70;
    *a180.GetValueAddress() = record->w168;
    *a1A8.GetValueAddress() = record->wc4;
    *a1D0.GetValueAddress() = record->we0;
    *a1F8.GetValueAddress() = record->w1c;
    *a220.GetValueAddress() = record->w118;
    {
        int *p = a248.GetValueAddress();
        *p = record->price;
    }
    {
        int *p = a258.GetValueAddress();
        *p = record->presentationFlags;
    }
    {
        bool *p = a88.GetValueAddress();
        *p = record->isBioWare;
    }
    {
        bool *p = a98.GetValueAddress();
        *p = record->isGameVersionCompatible;
    }
    aA8.Set(record->w8c);
    a78.Set(record->hasBeenSeen);
    *a32C.GetValueAddress() = record->w184;

    for (unsigned int i = 0; i < record->v1c0.size(); ++i)
    {
        a2E4.GetValueAddress()->push_back(record->v1c0[i].id);
        a300.GetValueAddress()->push_back(record->v1c0[i].name);
    }

    for (unsigned int i = 0; i < record->v1b0.size(); ++i)
    {
        a290.GetValueAddress()->push_back(record->v1b0[i].unk1c);
        a2AC.GetValueAddress()->push_back(record->v1b0[i].w00);
        a2C8.GetValueAddress()->push_back(record->v1b0[i].w24);
    }

    a0F8.NotifyObservers();
    a0D0.NotifyObservers();
    a120.NotifyObservers();
    a148.NotifyObservers();
    a158.NotifyObservers();
    a180.NotifyObservers();
    a1A8.NotifyObservers();
    a1D0.NotifyObservers();
    a1F8.NotifyObservers();
    a220.NotifyObservers();
    a248.NotifyObservers();
    a258.NotifyObservers();
    a88.NotifyObservers();
    a290.NotifyObservers();
    a2AC.NotifyObservers();
    a2C8.NotifyObservers();
    a2E4.NotifyObservers();
    a300.NotifyObservers();
    a98.NotifyObservers();
    a32C.NotifyObservers();
}
