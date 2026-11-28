struct Releasable
{
    virtual void vf00(int flag);
};

struct KeyedEntry
{
    unsigned key;
    Releasable *obj;
    unsigned value;
};

class EffectMatcherVector
{
  public:
    void PushBack(void *item);
};

class KeyedEntryList : public EffectMatcherVector
{
  public:
    void GetFirstAndLast(void *outFirst, void *outLast);
    void RemoveValue(void *value);
    static KeyedEntryList s_entries;
    static void Replace(unsigned key, void *object, unsigned extra);
};

// FUNCTION: 0x00706DE0
void KeyedEntryList::Replace(unsigned key, void *object, unsigned extra)
{
    void *first;
    void *last;
    unsigned original = (unsigned)object;
    if (original != 0)
    {
        KeyedEntry entry;
        entry.key = key;
        entry.value = extra;
        entry.obj = (Releasable *)original;
        s_entries.GetFirstAndLast(&first, &last);
        KeyedEntry *value = (KeyedEntry *)first;
        KeyedEntry *end = (KeyedEntry *)last;
        while (value < end)
        {
            if (value->key == key)
            {
                Releasable *old = value->obj;
                if ((unsigned)old != original && old != 0)
                {
                    old->vf00(1);
                }
                s_entries.RemoveValue(value);
                break;
            }
            ++value;
        }
        s_entries.EffectMatcherVector::PushBack(&entry);
    }
}
