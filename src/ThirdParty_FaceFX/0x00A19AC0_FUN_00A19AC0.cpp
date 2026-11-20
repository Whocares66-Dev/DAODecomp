class GraphicsDriver {
public:
    bool FUN_00A08FE0(const char*);
};
class Stub {
public:
    virtual Stub* Get();
    GraphicsDriver* ReturnThis();
};
struct Entry { int value; const char* name; int unk8; };
extern Entry DAT_00B57BF0[9];
struct NameEntry { const char* name; int unk4; int unk8; };
extern NameEntry DAT_00B57BF4[9];

// Finds the registered type corresponding to an object's type name.
// FUNCTION: 0x00A19AC0
int __stdcall FUN_00A19AC0(Stub* object)
{
    GraphicsDriver* type = object->Get()->ReturnThis();
    int i = 0;
    NameEntry* entry = DAT_00B57BF4;
    do {
        if (type->FUN_00A08FE0(entry->name))
            return DAT_00B57BF0[i].value;
        ++entry;
        ++i;
    } while ((int)entry < (int)(DAT_00B57BF4 + 9));
    return -1;
}


