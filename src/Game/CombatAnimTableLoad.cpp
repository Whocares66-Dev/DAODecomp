#include "CombatAnimTable.h"
#include "CRules.h"
#include "C2DASource.h"
#include "GdaStore.h"

template <class T> void ECBase::ECDynArray<T>::append(const ECDynArray *other)
{
    this->reserve(this->size() + other->size());
    this->insert(this->end(), other->begin(), other->end());
}

extern CRules *g_rules;

template <> __forceinline ECBase::ECDynArray<unsigned int>::~ECDynArray()
{
}
template __declspec(noinline) __declspec(nothrow) void std::vector<unsigned int>::_Tidy();

template <class M> __forceinline ECBase::ECDynArray<unsigned int> *const &LookupRef(M &m, const unsigned int &k)
{
    typename M::Tree::const_iterator it = m.entries.find(k);
    return it != m.entries.end() ? it->second : m.defaultValue;
}

// FUNCTION: 0x00A3A2E0
void CombatAnimTable::UnpackKey(unsigned int key, unsigned int *first, unsigned int *second, unsigned int *third)
{
    *first = ((int)key >> (thirdBits + secondBits)) & ((1 << firstBits) - 1);
    *second = ((int)key >> thirdBits) & ((1 << secondBits) - 1);
    *third = key & ((1 << thirdBits) - 1);
}

// FUNCTION: 0x00A3B240
void CombatAnimTable::Load(unsigned int tableId, void *firstColumns, void *secondColumns, void *thirdColumns)
{
    if (!g_rules)
        return;
    GdaStore *store = g_rules->gdaStore;
    C2DASource *table = store->FindTable(tableId);
    if (!table)
        return;

    ECBase::ECDynArray<int> *firstIds = static_cast<ECBase::ECDynArray<int> *>(firstColumns);
    ECBase::ECDynArray<int> *secondIds = static_cast<ECBase::ECDynArray<int> *>(secondColumns);
    ECBase::ECDynArray<int> *thirdIds = static_cast<ECBase::ECDynArray<int> *>(thirdColumns);

    ComputeColumnWidths(firstIds, &firstWidths, &firstBits, table);
    ComputeColumnWidths(secondIds, &secondWidths, &secondBits, table);
    ComputeColumnWidths(thirdIds, &thirdWidths, &thirdBits, table);

    typedef ECBase::ECDynArray<unsigned int> RowList;
    typedef Map<unsigned int, RowList *> RowMap;
    unsigned int requiredSecond, requiredThird;
    // Group source rows by the requirements encoded in their columns.
    RowMap rowsByRequirement;
    {
        unsigned int row = 1;
        if (table->vf14() > 1)
        {
            do
            {
                {
                    RowList firstValues(0), secondValues(0), thirdValues(0);
                    bool rowReadable = ReadRowColumns(row, firstIds, &firstValues, table);
                    rowReadable &= ReadRowColumns(row, secondIds, &secondValues, table);
                    rowReadable &= ReadRowColumns(row, thirdIds, &thirdValues, table);
                    if (rowReadable)
                    {
                        unsigned int firstMask = PackBitList(&firstValues, &firstWidths, firstBits);
                        unsigned int secondMask = PackBitList(&secondValues, &secondWidths, secondBits);
                        unsigned int thirdMask = PackBitList(&thirdValues, &thirdWidths, thirdBits);
                        unsigned int packedKey = PackKey(firstMask, secondMask, thirdMask);
                        unsigned int lookupKey = packedKey;
                        if (!rowsByRequirement.FindValue(lookupKey))
                        {
                            rowsByRequirement.entries.insert(
                                std::pair<unsigned int, RowList *>(packedKey, new RowList(0)));
                        }
                        RowList *rows = rowsByRequirement.FindValue(lookupKey);
                        const unsigned int *rowAddr = &row;
                        rows->push_back(*rowAddr);
                    }
                }
                unsigned int nextRow = row + 1;
                row = nextRow;
                if ((int)nextRow >= table->vf14())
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
                        unsigned int requiredKey = rowsByRequirement.Key(it);
                        unsigned int requiredFirst = 0;
                        requiredSecond = 0;
                        requiredThird = 0;
                        UnpackKey(requiredKey, &requiredFirst, &requiredSecond, &requiredThird);
                        bool firstMatches = (first & requiredFirst) == requiredFirst;
                        bool secondMatches = (requiredSecond == second);
                        bool thirdMatches = true;
                        RowList candidateColumns(0), requiredColumns(0);
                        SplitKey(third, &thirdWidths, thirdBits, &candidateColumns);
                        SplitKey(requiredThird, &thirdWidths, thirdBits, &requiredColumns);
                        for (unsigned int i = 0; i < candidateColumns.size(); ++i)
                        {
                            const unsigned int &columnMask = candidateColumns[i];
                            thirdMatches &= ((int)(columnMask & requiredColumns[i]) > 0 ||
                                             requiredColumns[i] == candidateColumns[i] ||
                                             (candidateColumns[i] != 0 && requiredColumns[i] == 0));
                        }
                        if (firstMatches && secondMatches && thirdMatches)
                        {
                            unsigned int destinationKey = PackKey(first, second, third);
                            RowList *const &existing = LookupRef(rowsByKey, destinationKey);
                            if (!existing)
                            {
                                rowsByKey.entries.insert(
                                    std::pair<unsigned int, RowList *>(destinationKey, new RowList(0)));
                            }
                            RowList *matchingRows = LookupRef(rowsByRequirement, requiredKey);
                            RowList *destinationRows = LookupRef(rowsByKey, destinationKey);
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
