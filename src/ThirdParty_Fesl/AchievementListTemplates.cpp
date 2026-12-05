// FLAGS: /O2 /Ob2 /Oy /GS- /Gy /GF /MT /GR- /DEASTL_USER_DEFINED_ALLOCATOR
#include "Fesl/FeslDateTime.h"
#include "Fesl/FeslUnknown_00436F30.h"
#include "Fesl/FeslUnknown_00437050.h"
#include "Fesl/FeslUnknown_004371B0.h"
#include "Fesl/FeslUnknown_00437920.h"
#include "Fesl/FeslUnknown_004385C0.h"
#include "Fesl/FeslUnknown_0043C330.h"
#include <EASTL/list.h>
#include <EASTL/sort.h>
#include <EASTL/string.h>

typedef Fesl::AwardResultMapImpl<Fesl::AchievementGrant>::Map ErrorMap;
typedef ErrorMap::base_type::base_type ErrorTree;
typedef ErrorTree::value_type ErrorValue;

typedef eastl::list<Fesl::AchievementHistoryEntry> HistoryList;
typedef HistoryList::iterator HistoryIterator;
typedef bool(__cdecl *HistoryOrder)(Fesl::AchievementHistoryEntry, Fesl::AchievementHistoryEntry);

struct InlineAwardHistoryRecord
{
    Fesl::AchievementService::Owner owner;
    Fesl::FeslDateTime date;
    int count;
    char name[32], group[32];
};
typedef eastl::list<Fesl::AwardHistoryRecord> RecordList;
typedef RecordList::iterator RecordIterator;
typedef bool(__cdecl *RecordOrder)(Fesl::AwardHistoryRecord, Fesl::AwardHistoryRecord);
typedef bool(__cdecl *InlineRecordOrder)(InlineAwardHistoryRecord, Fesl::AwardHistoryRecord);

typedef eastl::list<Fesl::AchievementGrant> AwardList;
typedef AwardList::const_iterator AwardConstIterator;
typedef eastl::list<Fesl::AchievementGroup> GroupList;
typedef bool(__cdecl *GroupOrder)(Fesl::AchievementGroup, Fesl::AchievementGroup);

template <> AwardList &AwardList::operator=(const AwardList &);
template <>
ErrorTree::iterator ErrorTree::DoInsertValueImpl(ErrorTree::node_type *pNodeParent, const ErrorTree::value_type &value,
                                                 bool bForceToLeft);
template <>
eastl::pair<ErrorTree::iterator, bool> ErrorTree::DoInsertValue(const ErrorTree::value_type &value, eastl::true_type);

// FUNCTION: 0x00437E70 eastl::insertion_sort
template void eastl::insertion_sort(HistoryIterator, HistoryIterator, HistoryOrder);

// FUNCTION: 0x00437F20 eastl::insertion_sort
template <> void eastl::insertion_sort(RecordIterator first, RecordIterator last, RecordOrder compare)
{
    typedef eastl::ListNode<Fesl::AwardHistoryRecord> RecordListNode;
    RecordListNode *firstNode = static_cast<RecordListNode *>(first.mpNode);
    RecordListNode *lastNode = static_cast<RecordListNode *>(last.mpNode);
    if (firstNode != lastNode)
    {
        for (RecordListNode *i = static_cast<RecordListNode *>(firstNode->mpNext); i != lastNode;
             i = static_cast<RecordListNode *>(i->mpNext))
        {
            Fesl::AwardHistoryRecord temp(i->mValue);
            RecordListNode *p = i;
            RecordListNode *prev = static_cast<RecordListNode *>(i->mpPrev);
            while (p != firstNode && reinterpret_cast<InlineRecordOrder>(compare)(
                                         *reinterpret_cast<InlineAwardHistoryRecord *>(&temp), prev->mValue))
            {
                p->mValue = prev->mValue;
                p = static_cast<RecordListNode *>(p->mpPrev);
                prev = static_cast<RecordListNode *>(prev->mpPrev);
            }
            p->mValue = temp;
        }
    }
}

// FUNCTION: 0x00438140 eastl::rbtree<Fesl::AchievementGrant *>::rbtree
template ErrorTree::rbtree(const ErrorTree::allocator_type &);

template <>
inline eastl::rbtree_iterator<ErrorValue, ErrorValue *, ErrorValue &>::rbtree_iterator(const node_type *pNode)
    : mpNode(static_cast<node_type *>(const_cast<node_type *>(pNode)))
{
}

// FUNCTION: 0x004381C0 eastl::rbtree<Fesl::AchievementGrant *>::find
template ErrorTree::iterator ErrorTree::find(Fesl::AchievementGrant *const &);

// FUNCTION: 0x00438500 eastl::ListBase<Fesl::AwardHistoryRecord>::DoClear
template void eastl::ListBase<Fesl::AwardHistoryRecord, eastl::allocator>::DoClear();

// FUNCTION: 0x00438530 eastl::ListBase<Fesl::FeslDateTime>::DoClear
template void eastl::ListBase<Fesl::FeslDateTime, eastl::allocator>::DoClear();

// FUNCTION: 0x00438560 eastl::list<Fesl::AwardHistoryRecord>::DoInsert
template void RecordList::DoInsert(eastl::ListNodeBase *, RecordList::const_iterator, RecordList::const_iterator,
                                   eastl::false_type);

// FUNCTION: 0x004385C0 GetError
template class Fesl::AwardResultMapImpl<Fesl::AchievementGrant>;

// FUNCTION: 0x00438600 eastl::rbtree<Fesl::AchievementGrant *, ...>::DoNukeSubtree
template void ErrorTree::DoNukeSubtree(ErrorTree::node_type *);

// FUNCTION: 0x004386F0 eastl::list<Fesl::AchievementHistoryEntry>::erase
template HistoryList::iterator HistoryList::erase(HistoryList::iterator, HistoryList::iterator);

// FUNCTION: 0x00438740 eastl::list<Fesl::AchievementHistoryEntry>::DoInsert
template void HistoryList::DoInsert<HistoryList::const_iterator>(eastl::ListNodeBase *, HistoryList::const_iterator,
                                                                 HistoryList::const_iterator, eastl::false_type);

// FUNCTION: 0x004387A0 eastl::list<Fesl::AwardHistoryRecord, eastl::allocator>::erase
template RecordList::iterator RecordList::erase(RecordList::iterator, RecordList::iterator);

// FUNCTION: 0x00438F30 eastl::ListBase<eastl::basic_string<char>>::DoClear
template void eastl::ListBase<eastl::string, eastl::allocator>::DoClear();

// FUNCTION: 0x0043A8C0 eastl::ListBase<Fesl::AchievementGrant, eastl::allocator>::DoClear
template void eastl::ListBase<Fesl::AchievementGrant, eastl::allocator>::DoClear();

// FUNCTION: 0x0043AB40 eastl::list<Fesl::AchievementGrant,eastl::allocator>::DoInsert<eastl::ListIterator<Fesl::AchievementGrant,Fesl::AchievementGrant const *,Fesl::AchievementGrant const &> >
template void AwardList::DoInsert<AwardConstIterator>(eastl::ListNodeBase *pNode, AwardConstIterator first,
                                                      AwardConstIterator last, eastl::false_type);

// FUNCTION: 0x0043ABA0 eastl::rbtree<Fesl::AchievementGrant *,eastl::pair<Fesl::AchievementGrant * const,int>,eastl::less<Fesl::AchievementGrant *>,eastl::fixed_node_pool<24,50,4,0,1,eastl::allocator>,eastl::use_first<eastl::pair<Fesl::AchievementGrant * const,int> >,1,1>::DoInsertValue
template ErrorTree::iterator ErrorTree::DoInsertValue(ErrorTree::iterator position, const ErrorTree::value_type &value,
                                                      eastl::true_type);

// FUNCTION: 0x0043B340 eastl::list<Fesl::AchievementGrant>::erase
template AwardList::iterator AwardList::erase(AwardList::iterator, AwardList::iterator);

// FUNCTION: 0x0043EE20 eastl::insertion_sort<eastl::ListIterator<Fesl::AchievementGroup, ...>>
template void eastl::insertion_sort(GroupList::iterator, GroupList::iterator, GroupOrder);
