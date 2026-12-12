// The original translation unit of the object 0x00A3A260..0x00A3B9F0 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "PCH/GamePCH.h"
#include <math.h>
#include <stdlib.h>
#include "CombatAnimTable.h"
#include "CombatAnimPicker.h"
#include "C2DASource.h"
#include "CRules.h"
#include "GdaStore.h"

extern CRules *g_rules;

typedef ECBase::ECDynArray<int> RowList;
typedef Map<int, RowList *> RowMap;

// CContentBank emits the shared specialization at 0x005BDF30.
extern template void RowMap::ClearMapOfOwnedVectors();

static inline RowList *const &LookupRows(RowMap &rows, const int &key)
{
    RowMap::Tree::const_iterator it = rows.entries.find(key);
    return it != rows.entries.end() ? it->second : rows.defaultValue;
}

// FUNCTION: 0x00A3A260
int CombatAnimTable::GetColumnBitWidth(unsigned int columnId, C2DASource *gdaTable)
{
    int bits = 0;
    for (int row = 0; row < gdaTable->vf14(); ++row)
    {
        int value;
        if (gdaTable->GetIntByRowId(row, columnId, &value))
            bits |= value;
    }
    return static_cast<int>(log(static_cast<double>(bits)) / log(2.0)) + 1;
}

// FUNCTION: 0x00A3A2E0
void CombatAnimTable::UnpackKey(unsigned int key, unsigned int *first, unsigned int *second, unsigned int *third)
{
    *first = ((int)key >> (thirdBits + secondBits)) & ((1 << firstBits) - 1);
    *second = ((int)key >> thirdBits) & ((1 << secondBits) - 1);
    *third = key & ((1 << thirdBits) - 1);
}

// FUNCTION: 0x00A3A340
unsigned int CombatAnimTable::PackKey(unsigned int first, unsigned int second, unsigned int third)
{
    return first << (secondBits + thirdBits) | second << thirdBits | third;
}

// FUNCTION: 0x00A3A370 std::advance<std::_Vector_const_iterator<int>,int>
// FUNCTION: 0x00A3A3B0
unsigned int CombatAnimTable::PackBitList(ECBase::ECDynArray<int> *values, ECBase::ECDynArray<int> *widths,
                                          int totalBits)
{
    unsigned int result = 0;
    int bits = totalBits;
    for (unsigned int i = 0; i < values->size(); ++i)
    {
        bits -= (*widths)[i];
        result |= (*values)[i] << bits;
    }
    return result;
}

// FUNCTION: 0x00A3A440
unsigned int CombatAnimTable::PackKeyFromLists(ECBase::ECDynArray<int> *firstValues, ECBase::ECDynArray<int> *secondValues,
                                              ECBase::ECDynArray<int> *thirdValues)
{
    unsigned int first = PackBitList(firstValues, &firstWidths, firstBits);
    unsigned int second = PackBitList(secondValues, &secondWidths, secondBits);
    unsigned int third = PackBitList(thirdValues, &thirdWidths, thirdBits);
    return PackKey(first, second, third);
}

// FUNCTION: 0x00A3A4A0
unsigned int CombatAnimTable::PickRandomRow(int key)
{
    ECBase::ECDynArray<int> *list = rowsByKey.FindValue(key);
    unsigned int count;
    if (list == 0 || (count = list->size()) < 1)
        return 0;
    unsigned int index = 0;
    if (count > 1)
        index = static_cast<unsigned int>(rand()) % count;
    return (*list)[index];
}

// FUNCTION: 0x00A3A510
unsigned int CombatAnimTable::PickRandomAnimation(ECBase::ECDynArray<int> *firstValues, ECBase::ECDynArray<int> *secondValues,
                                                 ECBase::ECDynArray<int> *thirdValues)
{
    return PickRandomRow(PackKeyFromLists(firstValues, secondValues, thirdValues));
}

// FUNCTION: 0x00A3A540 std::_Tree<std::_Tmap_traits<unsigned int,std::pair<unsigned int,unsigned int> > >::_Insert
// FUNCTION: 0x00A3A740 std::vector<int>::_Insert<std::_Vector_const_iterator<int> >
// FUNCTION: 0x00A3A980 std::_Tree<std::_Tmap_traits<unsigned int,std::pair<unsigned int,unsigned int> > >::insert
// FUNCTION: 0x00A3AA40 std::_Tree<std::_Tmap_traits<unsigned int,std::pair<unsigned int,unsigned int> > >::insert
// FUNCTION: 0x00A3AC00 ECBase::ECDynArray<int>::append

// FUNCTION: 0x00A3AC90 std::map<unsigned int,std::pair<unsigned int,unsigned int> >::operator[]
// FUNCTION: 0x00A3AD20
void CombatAnimTable::SplitKey(unsigned int key, ECBase::ECDynArray<int> *widths, int totalBits,
                               ECBase::ECDynArray<int> *outValues)
{
    int bits = totalBits;
    for (unsigned int i = 0; i < widths->size(); ++i)
    {
        bits -= (*widths)[i];
        unsigned int w = (*widths)[i];
        int value = ((int)key >> bits) & ((1 << w) - 1);
        outValues->push_back(value);
    }
}

// FUNCTION: 0x00A3AE10
void CombatAnimTable::ComputeColumnWidths(ECBase::ECDynArray<int> *columnIds, ECBase::ECDynArray<int> *outWidths,
                                          int *totalBits, C2DASource *gdaTable)
{
    *totalBits = 0;
    for (unsigned int i = 0; i < columnIds->size(); ++i)
    {
        int width = GetColumnBitWidth((*columnIds)[i], gdaTable);
        outWidths->push_back(width);
        *totalBits += width;
    }
}

// FUNCTION: 0x00A3AEF0
bool CombatAnimTable::ReadRowColumns(unsigned int row, ECBase::ECDynArray<int> *columnIds,
                                     ECBase::ECDynArray<int> *outValues, C2DASource *gdaTable)
{
    bool ok = true;
    for (unsigned int i = 0; i < columnIds->size(); ++i)
    {
        int value = 0;
        ok &= gdaTable->GetIntByRowId(row, (*columnIds)[i], &value);
        outValues->push_back(value);
    }
    return ok;
}

// FUNCTION: 0x00A3AFE0
unsigned int CombatAnimPicker::PickNonRepeating(int key, unsigned int attackerId)
{
    ECBase::ECDynArray<int> *list = rowsByKey.FindValue(key);
    if (list == 0 || list->Count() < 1)
        return 0;
    std::pair<unsigned int, unsigned int> prev = lastPickByAttacker.GetOrDefault(attackerId);
    unsigned int prevIndex = prev.first;
    unsigned int prevKey = prev.second;
    unsigned int index = 0;
    unsigned int count = list->Count();
    if (count > 1)
    {
        if (prevKey == static_cast<unsigned int>(key))
        {
            unsigned int step = 1;
            if (count > 2)
                step = rand() % (count - 2) + 1;
            index = (prevIndex + step) % count;
        }
        else
        {
            index = rand() % count;
            prevKey = static_cast<unsigned int>(key);
        }
        std::pair<unsigned int, unsigned int> &p = lastPickByAttacker.entries[attackerId];
        p.first = index;
        p.second = prevKey;
    }
    return (*list)[index];
}

// FUNCTION: 0x00A3B0D0
unsigned int CombatAnimPicker::PickAnimation(ECBase::ECDynArray<int> *firstValues,
                                             ECBase::ECDynArray<int> *secondValues,
                                             ECBase::ECDynArray<int> *thirdValues, unsigned int attackerId)
{
    return PickNonRepeating(PackKeyFromLists(firstValues, secondValues, thirdValues), attackerId);
}

// FUNCTION: 0x00A3B100
CombatAnimTable::CombatAnimTable()
{
}

// FUNCTION: 0x00A3B1A0
CombatAnimTable::~CombatAnimTable()
{
    rowsByKey.ClearMapOfOwnedVectors();
}

// FUNCTION: 0x00A3B240
void CombatAnimTable::Load(unsigned int tableId, ECBase::ECDynArray<int> *firstColumns, ECBase::ECDynArray<int> *secondColumns, ECBase::ECDynArray<int> *thirdColumns)
{
    if (!g_rules)
        return;
    GdaStore *store = g_rules->gdaStore;
    C2DASource *table = store->FindTable(tableId);
    if (!table)
        return;

    ComputeColumnWidths(firstColumns, &firstWidths, &firstBits, table);
    ComputeColumnWidths(secondColumns, &secondWidths, &secondBits, table);
    ComputeColumnWidths(thirdColumns, &thirdWidths, &thirdBits, table);

    unsigned int requiredSecond, requiredThird;
    // Group source rows by the requirements encoded in their columns.
    RowMap rowsByRequirement;
    {
        int row = 1;
        if (table->vf14() > 1)
        {
            do
            {
                {
                    RowList firstValues(0), secondValues(0), thirdValues(0);
                    bool rowReadable = ReadRowColumns(row, firstColumns, &firstValues, table);
                    rowReadable &= ReadRowColumns(row, secondColumns, &secondValues, table);
                    rowReadable &= ReadRowColumns(row, thirdColumns, &thirdValues, table);
                    if (rowReadable)
                    {
                        unsigned int firstMask = PackBitList(&firstValues, &firstWidths, firstBits);
                        unsigned int secondMask = PackBitList(&secondValues, &secondWidths, secondBits);
                        unsigned int thirdMask = PackBitList(&thirdValues, &thirdWidths, thirdBits);
                        int packedKey = static_cast<int>(PackKey(firstMask, secondMask, thirdMask));
                        if (!rowsByRequirement.FindValue(packedKey))
                        {
                            rowsByRequirement.entries.insert(std::pair<int, RowList *>(packedKey, new RowList(0)));
                        }
                        RowList *rows = rowsByRequirement.FindValue(packedKey);
                        rows->push_back(row);
                    }
                }
                int nextRow = row + 1;
                row = nextRow;
                if (nextRow >= table->vf14())
                    break;
            } while (true);
        }
    }

    int firstMax = (1 << firstBits) - 1;
    int secondMax = (1 << secondBits) - 1;
    int thirdMax = (1 << thirdBits) - 1;

    // Each concrete key collects the rows whose requirements it satisfies.
    for (unsigned int third = 0; (int)third <= thirdMax; ++third)
    {
        for (unsigned int second = 0; (int)second <= secondMax; ++second)
        {
            for (unsigned int first = 0; (int)first <= firstMax; ++first)
            {
                RowMap::Iterator it;
                if (rowsByRequirement.entries.empty())
                {
                    it.valid = false;
                }
                else
                {
                    it.it = rowsByRequirement.entries.begin();
                    it.valid = true;
                }
                if (it.valid)
                {
                    do
                    {
                        int requiredKey = rowsByRequirement.Key(it);
                        unsigned int requiredFirst = 0;
                        requiredSecond = 0;
                        requiredThird = 0;
                        UnpackKey((unsigned int)requiredKey, &requiredFirst, &requiredSecond, &requiredThird);
                        bool firstMatches = (first & requiredFirst) == requiredFirst;
                        bool secondMatches = (requiredSecond == second);
                        bool thirdMatches = true;
                        RowList candidateColumns(0), requiredColumns(0);
                        SplitKey(third, &thirdWidths, thirdBits, &candidateColumns);
                        SplitKey(requiredThird, &thirdWidths, thirdBits, &requiredColumns);
                        for (unsigned int i = 0; i < candidateColumns.size(); ++i)
                        {
                            const int &columnMask = candidateColumns[i];
                            thirdMatches &= ((columnMask & requiredColumns[i]) > 0 ||
                                             requiredColumns[i] == candidateColumns[i] ||
                                             (candidateColumns[i] != 0 && requiredColumns[i] == 0));
                        }
                        if (firstMatches && secondMatches && thirdMatches)
                        {
                            int destinationKey = (int)PackKey(first, second, third);
                            RowList *const &existing = LookupRows(rowsByKey, destinationKey);
                            if (!existing)
                            {
                                rowsByKey.entries.insert(std::pair<int, RowList *>(destinationKey, new RowList(0)));
                            }
                            RowList *matchingRows = LookupRows(rowsByRequirement, requiredKey);
                            RowList *destinationRows = LookupRows(rowsByKey, destinationKey);
                            if (destinationRows && matchingRows)
                            {
                                destinationRows->append(matchingRows);
                            }
                        }
                        rowsByRequirement.Next(it);
                    } while (it.valid);
                }
            }
        }
    }
}
