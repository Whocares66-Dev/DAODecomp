#define LOCSTRING_ASSIGN
#include "HeroInfo.h"
#include "CRules.h"
#include "Gff4/TemplateView.h"
#include "Gff4/StructReader.h"
#include "ECBase/ECString.h"
#include "C2DASource.h"
#include "LocString.h"

extern CRules *g_rules;

// FUNCTION: 0x006CBC20
HeroInfo::~HeroInfo()
{
}

typedef ECBase::ECString (Gff4::StructReader::*ReadWideString)(unsigned int, const ECBase::ECString &);

// FUNCTION: 0x006CC090
void HeroInfo::ReadMetaName(Gff4::StructReader reader, ECBase::ECString *dest)
{
    *dest = (reader.*
             reinterpret_cast<ReadWideString>(static_cast<void *(Gff4::StructReader::*)(void *, unsigned int, void *)>(
                 &Gff4::StructReader::ReadWStringById)))(0x41a7, L"");
}

// FUNCTION: 0x006CC440
void HeroInfo::ReadMetaRace(Gff4::StructReader reader, LocString *dest)
{
    LocString *out = LocString().CopyTo(dest);
    dest = 0;

    Gff4::TemplateView view;
    Gff4::Field *field = reader.GetTemplateView(&view)->FindFieldById(0x41a5);
    int rowId = reader.ReadDword(field, reinterpret_cast<unsigned int *>(&dest));
    C2DASource *table = g_rules->gdaStore->FindTable(0x5);
    if (table != 0)
    {
        int value;
        if (table->GetIntByRowId(rowId, 0xb22d0123, &value))
        {
            *out = LocString(value);
        }
    }
}

// FUNCTION: 0x006CC570
void HeroInfo::ReadMetaGender(Gff4::StructReader reader, LocString *dest)
{
    LocString *out = LocString().CopyTo(dest);
    dest = 0;

    Gff4::TemplateView view;
    Gff4::Field *field = reader.GetTemplateView(&view)->FindFieldById(0x41a4);
    int rowId = reader.ReadDword(field, reinterpret_cast<unsigned int *>(&dest));
    C2DASource *table = g_rules->gdaStore->FindTable(0x5c);
    if (table != 0)
    {
        int value;
        if (table->GetIntByRowId(rowId, 0xb22d0123, &value))
        {
            *out = LocString(value);
        }
    }
}

// FUNCTION: 0x006CC6A0
void HeroInfo::ReadMetaBackground(Gff4::StructReader reader, LocString *dest)
{
    LocString *out = LocString().CopyTo(dest);
    char buffer[4];
    *(unsigned int *)buffer = 0;
    void *field;
    {
        Gff4::TemplateView view;
        field = ((Gff4::TemplateView *)reader.GetTemplateView(&view))->FindFieldById(0x41a5);
    }
    int id1 = reader.ReadDword((unsigned int *)field, (unsigned int *)buffer);
    *(unsigned int *)buffer = 0;
    {
        Gff4::TemplateView view;
        field = ((Gff4::TemplateView *)reader.GetTemplateView(&view))->FindFieldById(0x41a6);
    }
    int rowId = reader.ReadDword((unsigned int *)field, (unsigned int *)buffer);
    C2DASource *t1 = (C2DASource *)g_rules->gdaStore->FindTable(5);
    C2DASource *t2 = (C2DASource *)g_rules->gdaStore->FindTable(0xd2);
    if (t1 != 0 && t2 != 0)
    {
        ECBase::ECString key;
        if (t1->GetStringByRowId(id1, 0xb49ca166, &key))
        {
            int value;
            bool ok = (unsigned char)t2->GetIntByRowId(rowId, key.ToLowerAscii().Crc32(), &value) != 0;
            if (ok)
            {
                *out = LocString(value);
            }
        }
    }
}

// FUNCTION: 0x006CCF30
HeroInfo::HeroInfo(ECBase::ECString name, unsigned __int64 time)
    : timestampLow(static_cast<unsigned int>(time)), timestampHigh(static_cast<int>(time >> 32)), m60(0),
      m70(ECBase::ECString()), m98(name), mB4(reinterpret_cast<const TlkString &>(LocString())), mE8(0),
      mF8(reinterpret_cast<const TlkString &>(LocString())), m12C(reinterpret_cast<const TlkString &>(LocString())),
      m160(reinterpret_cast<const TlkString &>(LocString())), m194(ECBase::ECString()), m1BC(ECBase::ECString()),
      m1E4(ECBase::ECString()), m20C(ECBase::ECString())
{
    AddNamedMember(L"Level", &m60);
    AddNamedMember(L"Name", &m70);
    AddNamedMember(L"Class", &mB4);
    AddNamedMember(L"ClassID", &mE8);
    AddNamedMember(L"Race", &mF8);
    AddNamedMember(L"Gender", &m12C);
    AddNamedMember(L"Background", &m160);
    AddNamedMember(L"LastPlayed", &m194);
    AddNamedMember(L"TimePlayed", &m1BC);
    AddNamedMember(L"LastLocation", &m20C);
    AddNamedMember(L"Screenshot", &m1E4);
}
