struct NamedItem { char pad[0x88]; int unk88; };
struct Date { int unk0; signed char unk4, unk5; short unk6; };
struct NamedList {
    NamedItem* FindByName(const char*);
    bool FUN_00431C20(const char*, int, int, int);
};
struct FeslInterface {
    virtual void f00(); virtual void f04(); virtual void f08(); virtual void f0c();
    virtual void f10(); virtual void f14(); virtual void f18(); virtual void f1c();
    virtual void f20(); virtual void f24(); virtual void f28(); virtual void f2c();
    virtual void f30(); virtual void f34(); virtual void f38(); virtual void f3c();
    virtual void f40(); virtual void f44(); virtual void f48(); virtual void f4c();
    virtual void f50(); virtual void f54(); virtual void f58(); virtual void f5c();
    virtual void f60(); virtual void f64(); virtual void f68(); virtual void f6c();
    virtual void f70(); virtual Date* f74();
};
FeslInterface* FUN_0041E260();
// Compares the current date against a named item's threshold and the supplied date.
// FUNCTION: 0x00431C20
bool NamedList::FUN_00431C20(const char* name, int a, int b, int c)
{
    NamedItem* item = FindByName(name);
    if (!item) return false;
    int threshold = item->unk88;
    Date* date = FUN_0041E260()->f74();
    int year = date->unk6 - c;
    int month = date->unk4 - b;
    if (year < threshold) return false;
    return (year != threshold || (month >= 0 && (month != 0 || date->unk5 - a >= 0))) ? true : false;
}


