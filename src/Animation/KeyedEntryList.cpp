#include "Animation/KeyedEntryList.h"
#include "Graphics/IBaseObject.h"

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
