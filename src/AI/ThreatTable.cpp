#include "PCH/AIPCH.h"
#include "ThreatTable.h"
#include "CCCreature.h"
#include "CClientExoApp.h"
#include "ThreatEntry.h"
#include <algorithm>

extern const double DAT_00ADE210;

ThreatEntry ThreatTable::s_outOfRangeEntry = {-1, 0.0f, 0.0f};

static inline float TotalThreat(const ThreatEntry &entry)
{
    return entry.threat + entry.proximity;
}

inline bool ThreatTable::EntryLess::operator()(const ThreatEntry &left, const ThreatEntry &right) const
{
    return TotalThreat(left) > TotalThreat(right);
}

// FUNCTION: 0x00740AF0
inline ThreatEntry *ThreatTable::GetEntry(unsigned int index)
{
    std::vector<ThreatEntry> &table = entries;
    if (index < table.size())
        return &table[index];
    return &s_outOfRangeEntry;
}

// FUNCTION: 0x00740B30 std::_Med3<ThreatEntry *,ThreatTable::EntryLess>
// FUNCTION: 0x00740C20 std::_Push_heap<ThreatEntry *,int,ThreatEntry,ThreatTable::EntryLess>

// FUNCTION: 0x00740CC0
unsigned int ThreatTable::ForScript_GetThreatEnemy(unsigned int index)
{
    unsigned int result = 0xffffffff;
    if (index < entries.size())
    {
        result = GetEntry(index)->id;
    }
    return result;
}

// FUNCTION: 0x00740D10
float ThreatTable::ForScript_GetThreatValueByIndex(unsigned int index)
{
    float result = 0.0f;
    if (index < entries.size())
    {
        ThreatEntry *entry = GetEntry(index);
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
        if (GetEntry(i)->id == objectId)
            result = i;
    }
    return result;
}

// FUNCTION: 0x00740E10 std::_Median<ThreatEntry *,ThreatTable::EntryLess>
// FUNCTION: 0x00740ED0 std::_Adjust_heap<ThreatEntry *,int,ThreatEntry,ThreatTable::EntryLess>

// FUNCTION: 0x00740FA0
float ThreatTable::ForScript_GetThreatValueByObjectID(unsigned int objectId)
{
    float result = 0.0f;
    unsigned int index = FindEntryIndex(objectId);
    if (index != 0xffffffff)
    {
        ThreatEntry *entry = GetEntry(index);
        result = entry->proximity + entry->threat;
    }
    return result;
}

// FUNCTION: 0x00741020 std::_Unguarded_partition<ThreatEntry *,ThreatTable::EntryLess>
// FUNCTION: 0x00741610 std::_Insertion_sort<ThreatEntry *,ThreatTable::EntryLess>
// FUNCTION: 0x007416C0 std::_Make_heap<ThreatEntry *,int,ThreatEntry,ThreatTable::EntryLess>

// FUNCTION: 0x00741730
ThreatEntry *ThreatTable::GetLastEntry()
{
    if (!entries.empty())
        return &entries.back();
    return &s_outOfRangeEntry;
}

// FUNCTION: 0x007417A0 std::_Sort_heap<ThreatEntry *,ThreatTable::EntryLess>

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

// FUNCTION: 0x00741920 std::_Sort<ThreatEntry *,int,ThreatTable::EntryLess>

// FUNCTION: 0x00741A60
void ThreatTable::Sort(const EntryLess &comparer)
{
    std::sort(entries.begin(), entries.end(), comparer);
}

namespace
{
class ThreatUpdate
{
  public:
    ThreatUpdate(const Math::Vector4f *origin, float change) : position(origin), amount(change)
    {
    }

    void Apply(ThreatEntry &entry) const
    {
        const float value = entry.threat + amount;
        entry.threat = value < DAT_00ADE210 ? 0.0f : value;
    }

    float PlanarDistanceTo(const CCCreature &creature) const
    {
        Math::Vector4f delta(_mm_sub_ps(position->v, creature.position.v));
        delta.z = 0.0f;
        const float squared = delta.x * delta.x + delta.y * delta.y + delta.z * delta.z;
        return sqrt(squared);
    }

  private:
    const Math::Vector4f *position;
    float amount;
};
} // namespace

// FUNCTION: 0x00741AC0
void ThreatTable::UpdateAndSort(float amount, const Math::Vector4f *position)
{
    static float s_proximityMax = 100.0f;
    static float s_proximityRange = 60.0f;
    const ThreatUpdate update(position, amount);
    for (unsigned int i = 0; i < entries.size(); ++i)
    {
        update.Apply(*GetEntry(i));

        float proximity = 0.0f;
        unsigned int id = GetEntry(i)->id;
        CCCreature *creature = g_clientExoApp->GetCreatureById(id);
        if (creature)
        {
            const float distance =
                update.PlanarDistanceTo(*creature) < DAT_00ADE210 ? 0.0f : update.PlanarDistanceTo(*creature);
            if (distance < s_proximityRange)
                proximity = ((s_proximityRange - distance) / s_proximityRange) * s_proximityMax;
        }

        ThreatEntry *entry = GetEntry(i);
        entry->proximity = proximity < DAT_00ADE210 ? 0.0f : proximity;
    }
    std::sort<EntryArray::iterator, const EntryLess &>(entries.begin(), entries.end(), EntryLess());
}

// FUNCTION: 0x00741CF0
template <> ECBase::ECDynArray<ThreatEntry>::ECDynArray(unsigned int count)
{
    if (count > 0)
        resize(count, MakeDefaultThreatEntry());
}

// FUNCTION: 0x00741D70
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
        entry = GetEntry(index);
        value = entry->threat + value;
        value = static_cast<float>(value < DAT_00ADE210 ? 0.0 : value);
        clamped = value;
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
