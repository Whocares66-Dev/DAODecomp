#include "Journal.h"
#include "JournalEntry.h"
#include "CClientExoApp.h"
#include "CCModule.h"
#include "AIMaster.h"
#include "CScriptEvent.h"

template <> void std::vector<JournalEntry *>::_Tidy() throw();
template <> ECBase::ECDynArray<JournalEntry *>::ECDynArray(unsigned int count);
template <> void std::vector<JournalEntry *>::push_back(JournalEntry *const &value);

static __forceinline void AppendEntry(
    SmartData::Attribute<ECBase::ECDynArray<JournalEntry *>, SmartData::IndexedPointerMemberLookup> &attr,
    JournalEntry *const &value)
{
    ECBase::ECDynArray<JournalEntry *> *vec = attr.GetValueAddressForChange();
    if (vec->InlineSize() < vec->capacity())
    {
        JournalEntry **last = vec->RawLast();
        *last = value;
        vec->RawLastRef() = last + 1;
    }
    else
    {
        vec->insert(vec->end(), value);
    }
    attr.NotifyObservers();
}

static __forceinline void SetBoolAttr(SmartData::Attribute<bool> &attr, bool value)
{
    *attr.GetValueAddress() = value;
    attr.NotifyObservers();
}

static __forceinline void CallSetActivePlot(Journal *self, const ECBase::ECString &name)
{
    self->SetActivePlot(const_cast<ECBase::ECString *>(&name));
}

// FUNCTION: 0x006F5380
void Journal::CompletePlot(const ECBase::ECString &resref, bool fireEvent)
{
    ECBase::ECDynArray<JournalEntry *> *list = plotList.GetValueAddress();
    int index = FindEntryIndexByResRef(resref, list);
    if (index == -1)
    {
        return;
    }
    JournalEntry *entry = (*list)[index];
    SetBoolAttr(entry->completed, true);
    if (!entry->parentPlot.GetValueAddress()->empty())
    {
        return;
    }
    ECBase::ECDynArray<JournalEntry *> entries(0);
    for (unsigned int i = 0; i < list->InlineSize(); ++i)
    {
        // The vector's own range check runs before the defaulting accessor: its
        // dead _invalid_parameter path is removed, but the accessor's range test
        // (the same test as the loop's) stays in the exe (+0xcb..+0xd9).
        list->CheckedAt(i);
        JournalEntry *item = (*list)[i];
        JournalEntry *root = item;
        int parentIndex;
        do
        {
            parentIndex = FindEntryIndexByResRef(*root->parentPlot.GetValueAddress(), list);
            if (parentIndex != -1)
            {
                root = (*list)[parentIndex];
            }
        } while (parentIndex != -1);
        if (root->resRef.GetValueAddress()->EqualsNoCase(resref) && entries.IndexOf(item) == -1)
        {
            entries.push_back(item);
        }
    }
    for (unsigned int i = 0; i < entries.InlineSize(); ++i)
    {
        *entries[i]->updated.GetValueAddress() = false;
        entries[i]->updated.NotifyObservers();
        plotList.GetValueAddressForChange()->RemoveValue(entries[i]);
        plotList.NotifyObservers();
        AppendEntry(completedPlots, entries[i]);
    }
    if (*activePlot.GetValueAddress() == entry)
    {
        CallSetActivePlot(this, L"");
    }
    AIMaster *ai;
    if (fireEvent && g_clientExoApp != 0 && g_clientExoApp->GetModule() != 0 && (ai = g_clientExoApp->aiMaster) != 0)
    {
        CCModule *module = g_clientExoApp->GetModule();
        unsigned int id = module->CGameObject_data.Get();
        CScriptEvent *event = new CScriptEvent;
        event->type = 0x62;
        event->creator = id;
        event->SetString(0, entry->unk80.GetValueAddress()->GetText());
        ai->AddEventDeltaTime(0, 0, id, id, 10, reinterpret_cast<int>(event));
    }
}
