#include "GASFnCall.h" // verified class header (tools/adopt.py)

void __fastcall FUN_00980BF0(State *) throw();
struct Value
{
    unsigned char tag;
    int pad[3];
    ~Value() throw();
    void FUN_00983480(const Value *) throw();
    void FUN_00983360() throw();
};
inline Value::~Value() throw()
{
    if (tag >= 5)
        FUN_00983360();
}

inline GASFnCall::~GASFnCall()
{
    FUN_00980BF0(&unk0C);
}
struct Wrapper
{
    void *object;
    int unk4;
    void FUN_00980CD0(const GASFnCall &, int) throw();
};
struct Log
{
    virtual void f0();
    virtual bool f1();
};
void __cdecl FUN_009333D0(Log *, const char *);
struct Data
{
    int pad[4];
    Wrapper wrapper;
};
struct Object
{
    unsigned char tag;
    Data *data;
};
__forceinline void invoke(Object *self, int zero, Value *value, int arg, void *log) throw()
{
    self->data->wrapper.FUN_00980CD0(GASFnCall((int)value, arg, (int)log, 0, 0), zero);
}
// Invokes the getter and copies its result, or logs a missing getter.
// From src/ThirdParty_Scaleform/0x00983070_FUN_00983070.cpp
// FUNCTION: 0x00983070
bool __fastcall GetPropertyValue(Object *self, void *, Log *log, int arg, Value *result)
{
    if (self->tag == 9 && log)
    {
        if (self->data->wrapper.object)
        {
            Value value;
            value.tag = 0;
            invoke(self, 0, &value, arg, log);
            result->FUN_00983480(&value);
            return true;
        }
        if (log->f1())
            FUN_009333D0(log, "Error: getter method is null.");
    }
    return false;
}

struct Fields
{
    int FUN_00984EC0(Fields *value);
};
struct Entry
{
    int next;
    int hash;
    Fields *value;
};
struct Entries
{
    int pad[2];
    Entry entries[1];
};
struct Table
{
    Entries *entries;
};

// Searches a chain of entries for a matching value.
// From src/ThirdParty_Scaleform/0x00985640_FUN_00985640.cpp
// FUNCTION: 0x00985640
int __fastcall FUN_00985640(Table *self, void *, Fields **key, int hash)
{
    Entry *entry = &self->entries->entries[hash];
    int index = hash;
    if (entry->next != -2 && entry->hash == hash)
    {
        do
        {
            if (entry->hash == hash)
            {
                Fields *candidate = entry->value;
                Fields *other = *key;
                if ((char)candidate->FUN_00984EC0(other))
                    return index;
            }
            index = entry->next;
            if (index == -1)
                break;
            entry = &self->entries->entries[index];
        } while (true);
    }
    return -1;
}
