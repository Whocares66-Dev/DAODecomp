// Candidate for 0x0080D140 Backpack::Save. Check: python tools/daocheck.py
// <this file> Put the declarations it needs above (classes, callees, globals),
// then the function.

// The original never reads ecx: the first stack argument is the save struct,
// and SaveItemList is called with two stack arguments and no ecx setup.
class ListItemLocation
{
  public:
    static void __stdcall SaveItemList(void *blockRef, unsigned int arg);
};

class Backpack
{
  public:
    static void __stdcall Save(void *saveStruct);
};

// FUNCTION: 0x0080D140
void __stdcall Backpack::Save(void *saveStruct)
{
    ListItemLocation::SaveItemList(saveStruct, 0x3f52);
}
