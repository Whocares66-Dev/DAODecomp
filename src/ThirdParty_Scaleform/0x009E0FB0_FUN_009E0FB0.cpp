// Candidate for 0x009E0FB0 FUN_009E0FB0. Check: python tools/daocheck.py <this file>

// Owner: the object at this+0x72c (its key lookup is 0x009E01D0, matched elsewhere).
struct Link {
    Link *next; Link *prev;
    static __forceinline void Move(Link *n, Link *s) {
        n->next->prev = n->prev;
        n->prev->next = n->next;
        n->next = s->next;
        n->prev = s;
        s->next->prev = n;
        s->next = n;
    }
    __forceinline void Unlink() { next->prev = prev; prev->next = next; }
    __forceinline void InsertAfter(Link *s) {
        next = s->next; prev = s; s->next->prev = this; s->next = this;
    }
};
struct Item { int pad[3]; Link *link; };
class Owner {
public:
    Item *FUN_009E01D0(unsigned int *key);
};

// The class of `this` is not named in the packet: a stand-in with the members used here.
class Host {
public:
    Item *FUN_009E0FB0(int *param_1, unsigned int *param_2, char param_3,
                      unsigned int *param_4, unsigned int param_5, unsigned int *param_6);
    Item *FUN_009E0340(int *param_1, unsigned int *param_2, char param_3,
                      unsigned int *param_4, unsigned int param_5, unsigned int *param_6);
    char pad0[0x72c];
    Owner owner;                                  // +0x72c
    char pad1[0x758 - 0x72c - 1];
    Link lru;                                     // +0x758
};

// Moves an existing lookup entry to the front of the circular list, or creates it, and returns the entry.
// FUNCTION: 0x009E0FB0
Item *Host::FUN_009E0FB0(int *param_1, unsigned int *param_2, char param_3,
                        unsigned int *param_4, unsigned int param_5, unsigned int *param_6)
{
    Item *it = owner.FUN_009E01D0(param_2);
    if (it) {
        Link *s = (Link *)((char *)this + 0x758);
        Link *n = it->link;
        n->next->prev = n->prev;
        n->prev->next = n->next;
        n->next = s->next;
        n->prev = s;
        s->next->prev = n;
        s->next = n;
        return it;
    }
    return FUN_009E0340(param_1, param_2, param_3, param_4, param_5, param_6);
}




