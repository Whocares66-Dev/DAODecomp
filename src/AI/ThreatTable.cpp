#include "PCH/AIPCH.h"
#include "ThreatTable.h"
#include "CClientExoApp.h"
#include "ThreatEntry.h"

extern const double DAT_00ADE210;

template __declspec(noinline) void std::vector<ThreatEntry>::resize(size_type, ThreatEntry);
template __declspec(noinline) void std::vector<ThreatEntry>::_Tidy();

ThreatEntry ThreatTable::s_outOfRangeEntry = {-1, 0.0f, 0.0f};

static __forceinline float TotalThreat(const ThreatEntry &entry)
{
    return entry.threat + entry.proximity;
}

inline bool ThreatTable::EntryLess::operator()(const ThreatEntry &left, const ThreatEntry &right) const
{
    return TotalThreat(left) > TotalThreat(right);
}

static __forceinline ThreatEntry MakeDefaultThreatEntry()
{
    ThreatEntry entry;
    entry.id = -1;
    entry.threat = 0.0;
    entry.proximity = 0.0;
    return entry;
}

static __forceinline ThreatEntry *GetThreatEntryInline(std::vector<ThreatEntry> &entries, unsigned int index)
{
    if (index < entries.size())
        return &entries[index];
    return &ThreatTable::s_outOfRangeEntry;
}

// FUNCTION: 0x00740AF0
ThreatEntry *ThreatTable::GetEntry(unsigned int index)
{
    return GetThreatEntryInline(entries, index);
}

// FUNCTION: 0x00740CC0
unsigned int ThreatTable::ForScript_GetThreatEnemy(unsigned int index)
{
    unsigned int result = 0xffffffff;
    if (index < entries.size())
    {
        // volatile prevents VC8 from folding the entry load into a different register order
        const volatile ThreatEntry *entry = &entries[index];
        result = entry->id;
    }
    return result;
}

// FUNCTION: 0x00740D10
float ThreatTable::ForScript_GetThreatValueByIndex(unsigned int index)
{
    float result = 0.0f;
    if (index < entries.size())
    {
        ThreatEntry *entry = &entries[index];
        result = entry->proximity + entry->threat;
    }
    return result;
}

// FUNCTION: 0x00740D70
int ThreatTable::FindEntryIndex(unsigned int objectId)
{
    unsigned int result = 0xffffffff;
    unsigned int count = entries.size();
    for (unsigned int i = 0; i < count; ++i)
    {
        if (GetThreatEntryInline(entries, i)->id == objectId)
            result = i;
    }
    return result;
}

// FUNCTION: 0x00740FA0
float ThreatTable::ForScript_GetThreatValueByObjectID(unsigned int objectId)
{
    float result = 0.0f;
    unsigned int index = FindEntryIndex(objectId);
    if (index != 0xffffffff)
    {
        ThreatEntry *entry = GetThreatEntryInline(entries, index);
        result = entry->proximity + entry->threat;
    }
    return result;
}

// FUNCTION: 0x00741730
ThreatEntry *ThreatTable::GetLastEntry()
{
    if (!entries.empty())
        return &entries.back();
    return &s_outOfRangeEntry;
}

// FUNCTION: 0x00741840
void ThreatTable::RemoveAt(unsigned int index)
{
    if (index < entries.size())
    {
        entries.erase(entries.begin() + index, entries.begin() + index + 1);
    }
}

// FUNCTION: 0x00741900
void ThreatTable::ForScript_ClearEnemyThreat(unsigned int objectId)
{
    unsigned int index = FindEntryIndex(objectId);
    if (index != 0xffffffff)
    {
        RemoveAt(index);
    }
}

static __forceinline void SortChecked(ThreatEntry *first, ThreatEntry *last, ThreatTable::EntryLess pred)
{
    std::_Sort(first, last, last - first, pred);
}

// FUNCTION: 0x00741A60
void ThreatTable::Sort(const EntryLess &comparer)
{
    ThreatEntry *first;
    ThreatEntry *last = std::_Checked_base(entries.end());
    first = std::_Checked_base(entries.begin());
    SortChecked(first, last, comparer);
}

static __forceinline float PlanarDistance(__m128 difference, double z)
{
    Math::Vector4f delta;
    delta.v = difference;
    float squared = static_cast<float>(delta.x * delta.x + delta.y * delta.y + z * z);
    return static_cast<float>(sqrt(squared));
}

// FUNCTION: 0x00741AC0
void ThreatTable::UpdateAndSort(float amount, const Vec4 *position)
{
    static float s_proximityRange = 60.0f;
    static float s_proximityMax = 100.0f;
    const Vec4 *volatile pos = position;
    // VC8 emits calls for these loop checks while inlining size() in the entry
    // lookups.
    std::vector<ThreatEntry>::size_type (std::vector<ThreatEntry>::*const entryCount)() const =
        &std::vector<ThreatEntry>::size;
    float clamped;
    unsigned int i = 0;
    if ((entries.*entryCount)() > 0)
    {
        do
        {
            ThreatEntry *entry = GetThreatEntryInline(entries, i);
            float value = entry->threat + amount;
            // volatile casts match the exe's exact x87 spill/reload sequence around the clamp
            static_cast<volatile float &>(clamped) = static_cast<float>(value < DAT_00ADE210 ? 0.0 : value);
            static_cast<volatile float &>(entry->threat) = static_cast<volatile float &>(clamped);

            value = 0.0f;
            unsigned int id = GetThreatEntryInline(entries, i)->id;
            CCCreature *creature = g_clientExoApp->GetCreatureById(id);
            if (creature)
            {
                __m128 delta = _mm_sub_ps(*reinterpret_cast<const __m128 *>(pos), creature->position.v);
                double z = 0.0;
                clamped = static_cast<float>(PlanarDistance(delta, z) < DAT_00ADE210 ? 0.0 : PlanarDistance(delta, z));
                if (clamped < s_proximityRange)
                    value = ((s_proximityRange - clamped) / s_proximityRange) * s_proximityMax;
            }

            entry = GetThreatEntryInline(entries, i);
            // volatile casts match the exe's exact x87 spill/reload sequence around the clamp
            static_cast<volatile float &>(value) = static_cast<float>(value < DAT_00ADE210 ? 0.0 : value);
            entry->proximity = static_cast<volatile float &>(value);
            ++i;
        } while (i < (entries.*entryCount)());
    }
    EntryLess comparer;
    ThreatEntry *first;
    ThreatEntry *last = std::_Checked_base(entries.end());
    first = std::_Checked_base(entries.begin());
    std::_Sort(first, last, last - first, comparer);
}

// FUNCTION: 0x00741CF0
__declspec(noinline) ThreatTable::EntryArray::EntryArray(unsigned int count)
{
    if (count > 0)
        resize(count, MakeDefaultThreatEntry());
}

ThreatTable::ThreatTable() : entries(0)
{
}

// FUNCTION: 0x00741D80
void ThreatTable::ForScript_UpdateThreatTable(unsigned int objectId, float value)
{
    unsigned int count = entries.size();
    int index = FindEntryIndex(objectId);
    ThreatEntry *__restrict entry;
    // kept as double to preserve the exe's x87 fld/fstp sequence across both branches
    double clamped;
    if (index != -1)
    {
        entry = GetThreatEntryInline(entries, index);
        value = entry->threat + value;
        value = static_cast<float>(value < DAT_00ADE210 ? 0.0 : value);
        clamped = value;
        _ReadWriteBarrier();
    }
    else
    {
        if (count == 5)
        {
            ThreatEntry *last = GetEntry(4);
            float total = last->proximity + last->threat;
            if (value < total)
                return;
        }
        Resize(entries.size() + 1);
        entry = GetLastEntry();
        entry->id = objectId;
        value = static_cast<float>(value < DAT_00ADE210 ? 0.0 : value);
        clamped = value;
    }
    entry->threat = static_cast<float>(clamped);
    Sort(EntryLess());
    if (count > 5)
        RemoveAt(count - 1);
}

// FUNCTION: 0x00741EC0
ThreatTable::~ThreatTable()
{
    Resize(0);
}
