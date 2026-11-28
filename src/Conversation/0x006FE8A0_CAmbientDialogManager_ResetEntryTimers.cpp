#include <string.h>
#include "AmbientDialogEntry.h" // verified class header (tools/adopt.py)
void __cdecl _invalid_parameter_noinfo();
namespace ECBase
{
template <class K, class V> class ECHashMap
{
  public:
    struct Node
    {
        Node *next;
        Node *prev;
        K first;
        V second;
    };
    struct List
    {
        int unk0;
        Node *head;
        unsigned count;
    };
    struct iterator
    {
        List *owner;
        Node *node;
        iterator(List *o, Node *n) : owner(o), node(n)
        {
        }
        iterator(const iterator &other)
        {
            memcpy((void *)this, &other, sizeof(*this));
        }
        Node *operator->() const
        {
            if (!owner)
                _invalid_parameter_noinfo();
            if (node == owner->head)
                _invalid_parameter_noinfo();
            return node;
        }
        iterator &operator++()
        {
            if (!owner)
                _invalid_parameter_noinfo();
            if (node == owner->head)
                _invalid_parameter_noinfo();
            node = node->next;
            return *this;
        }
        bool operator!=(const iterator &other) const
        {
            if (!owner || owner != other.owner)
                _invalid_parameter_noinfo();
            return node != other.node;
        }
    };
    int unk0;
    List map;
    bool empty() const
    {
        return map.count == 0;
    }
    iterator begin()
    {
        return iterator(&map, map.head->next);
    }
    iterator end()
    {
        return iterator(&map, map.head);
    }
};
} // namespace ECBase
class CAmbientDialogManager
{
  public:
    void ResetEntryTimers();
    int unk0;
    ECBase::ECHashMap<unsigned int, AmbientDialogEntry *> entries;
};
// FUNCTION: 0x006FE8A0
void CAmbientDialogManager::ResetEntryTimers()
{
    if (!entries.empty())
    {
        ECBase::ECHashMap<unsigned int, AmbientDialogEntry *>::iterator it = entries.begin();
        do
        {
            AmbientDialogEntry *entry = it->second;
            if (entry)
                entry->timer = 0.0;
            ++it;
        } while (it != entries.end());
    }
}
