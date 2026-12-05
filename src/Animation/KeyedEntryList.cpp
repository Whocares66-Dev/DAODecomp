#include "PCH/AnimationPCH.h"
#include "Animation/KeyedEntryList.h"
#include "Graphics/IBaseObject.h"
#include <algorithm>

// FUNCTION: 0x007065D0
void KeyedEntryList::GetFirstAndLast(void *outFirst, void *outLast)
{
    if (!entries.empty())
    {
        *(Entry **)outFirst = &entries.front();
        *(Entry **)outLast = &entries.back() + 1;
        return;
    }
    *(Entry **)outFirst = 0;
    *(Entry **)outLast = 0;
}

// FUNCTION: 0x00706700
bool KeyedEntryList::ReleaseIfListed(void *object)
{
    Entry *first;
    Entry *last;
    s_entries.GetFirstAndLast(&first, &last);
    Entry *entry = first;
    Entry *end = last;
    if (entry >= end)
    {
        return false;
    }
    do
    {
        if (entry->obj == object)
        {
            reinterpret_cast<Graphics::IBaseObject *>(entry->obj)->ClearFlagBits(1);
            return true;
        }
        ++entry;
    } while (entry < end);
    return false;
}

// FUNCTION: 0x00706750
void KeyedEntryList::RemoveValue(void *value)
{
    entries.erase(std::remove(entries.begin(), entries.end(), *(Entry *)value), entries.end());
}

// FUNCTION: 0x007067C0
void *KeyedEntryList::TakeByKey(unsigned key, unsigned *extra)
{
    Entry *first;
    Entry *last;
    s_entries.GetFirstAndLast(&first, &last);
    for (Entry *entry = first; entry < last; ++entry)
    {
        if (entry->key == key)
        {
            *extra = entry->value;
            Graphics::IBaseObject *model = reinterpret_cast<Graphics::IBaseObject *>(entry->obj);
            s_entries.RemoveValue(entry);
            if (model != 0)
            {
                model->SetFlagBits(1);
            }
            return model;
        }
    }
    return 0;
}

// From src/Animation/0x00706DE0_KeyedEntryList_Replace.cpp
// FUNCTION: 0x00706DE0
void KeyedEntryList::Replace(unsigned key, void *object, unsigned extra)
{
    void *first;
    void *last;
    unsigned original = (unsigned)object;
    if (original != 0)
    {
        Entry entry;
        entry.key = key;
        entry.value = extra;
        entry.obj = static_cast<AnimModel *>(object);
        s_entries.GetFirstAndLast(&first, &last);
        Entry *value = (Entry *)first;
        Entry *end = (Entry *)last;
        while (value < end)
        {
            if (value->key == key)
            {
                AnimModel *old = value->obj;
                if ((unsigned)old != original && old != 0)
                {
                    delete reinterpret_cast<Graphics::IBaseObject *>(old);
                }
                s_entries.RemoveValue(value);
                break;
            }
            ++value;
        }
        s_entries.entries.push_back(entry);
    }
}

// FUNCTION: 0x00AD18C0 `dynamic initializer for 'KeyedEntryList::s_entries''
// FUNCTION: 0x00AD7430 `dynamic atexit destructor for 'KeyedEntryList::s_entries''
KeyedEntryList KeyedEntryList::s_entries;
