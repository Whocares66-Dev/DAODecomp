#include <string.h>

struct NamedItem {
    char pad[0x80];
    char name[1];
};

struct NamedList {
    virtual unsigned int GetCount();
    virtual NamedItem* GetAt(unsigned int index);
    NamedItem* FindByName(const char* name);
};

// Linear search of the list for the item whose name (at +0x80) equals the given string.
// FUNCTION: 0x00431B50
NamedItem* NamedList::FindByName(const char* name)
{
    for (unsigned int i = 0; i < GetCount(); i++) {
        NamedItem* item = GetAt(i);
        if (strcmp(item->name, name) == 0)
            return item;
    }
    return 0;
}
