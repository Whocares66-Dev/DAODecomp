// best attempt, score 0 (0 = match), GPT-6.1 Sol (Codex): NAME: 0x00649DB0
// std::list<void *>::insert cannot be right because the VC8 list has no
// overload returning pair<iterator,bool> and taking value plus
// optional-position pair. A diagnostic free fastcall wrapper in best.cpp
// matches all 135 bytes and all references (score 0), using real list/pair
// headers and declaration-only specializations of pair constructor and
// push_back. Shared if/else suffix setting second=true produced exact
// epilogues; separate returns scored 12, barriers scored 5. Wrapper
// name/calling convention is diagnostic, not a proven source declaration; do
// not file it as std::list::insert. Submitted genuine header instantiation
// remains score 42. Tool issue: target-name validation permits free wrapper to
// MATCH; accept --giveup still files any matching candidate, so nonmatching
// genuine instantiation submitted to preserve diagnostic best without falsely
// accepting.
#include <intrin.h>
#include <list>
#include <utility>
typedef std::list<void *> PointerList;
typedef std::pair<PointerList::iterator, bool> InsertResult;
template <> std::pair<PointerList::iterator, bool>::pair();
template <> void std::list<void *>::push_back(void *const &);
// Inserts before an optional iterator, or appends when no position was
// supplied.
// FUNCTION: 0x00649DB0
InsertResult *__fastcall InsertAtOptionalPosition(PointerList *items, void *, InsertResult *result, void *const &value,
                                                  const InsertResult &position)
{
    result->std::pair<PointerList::iterator, bool>::pair();
    if (position.second)
    {
        result->first = items->insert(position.first, value);
    }
    else
    {
        items->push_back(value);
        result->first = items->end();
        --result->first;
    }
    result->second = true;
    return result;
}
