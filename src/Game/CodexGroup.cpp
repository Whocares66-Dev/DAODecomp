#include "CodexGroup.h"
#include "CodexEntry.h"

template __declspec(noinline) std::vector<CodexEntry *>::size_type std::vector<CodexEntry *>::size() const;

// FUNCTION: 0x006EC7D0
void *CodexGroup::FindEntry(void *resRef)
{
    CodexEntry *result = 0;
    ECBase::ECDynArray<CodexEntry *> *list = codexList.GetValueAddress();
    unsigned int i = 0;
    if (list->size() > 0)
    {
        do
        {
            if (*(*list)[i]->resRef.GetValueAddress() == *static_cast<const ECBase::ECString *>(resRef))
            {
                result = (*list)[i];
                break;
            }
            ++i;
        } while (i < list->size());
    }
    return result;
}

// FUNCTION: 0x006EC880
void CodexGroup::RefreshUpdated()
{
    bool any = false;
    ECBase::ECDynArray<CodexEntry *> *list = codexList.GetValueAddress();
    unsigned int i = 0;
    if (list->size() > 0)
    {
        do
        {
            if ((*list)[i]->updated.Get())
            {
                any = true;
            }
            ++i;
        } while (i < list->size());
    }
    *updated.GetValueAddress() = any;
    updated.NotifyObservers();
}

// FUNCTION: 0x006EC900
void CodexGroup::ClearUpdated()
{
    ECBase::ECDynArray<CodexEntry *> *list = codexList.GetValueAddress();
    unsigned int i = 0;
    if (list->size() > 0)
    {
        do
        {
            *(*list)[i]->updated.GetValueAddress() = false;
            CodexEntry *entry = (*list)[i];
            entry->updated.NotifyObservers();
            ++i;
        } while (i < list->size());
    }
    *updated.GetValueAddress() = false;
    updated.NotifyObservers();
}

// FUNCTION: 0x006F2D20
CodexGroup::CodexGroup(const LocString &nameValue, int id)
    : name(nameValue), updated(false), codexList(ECBase::ECDynArray<CodexEntry *>(0)), codexGroup(id)
{
    AddNamedMember(L"Name", &name);
    AddNamedMember(L"Updated", &updated);
    AddNamedMember(L"CodexList", &codexList);
    AddNamedMember(L"CodexGroup", &codexGroup);
}

// FUNCTION: 0x006F2FB0
CodexGroup::~CodexGroup()
{
    codexList.GetValueAddress()->DestroyAll(0);
}
