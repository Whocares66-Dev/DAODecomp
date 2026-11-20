typedef int (__thiscall *VirtualFunction)(int*);
class GFxInitImportActions {
public:
    void FUN_00917F50(int*, int, int);
    void FUN_00918700(int*);
};
// Passes the object's virtual result and a zero flag to the import action helper.
// FUNCTION: 0x00918700
void GFxInitImportActions::FUN_00918700(int* p)
{
    FUN_00917F50(p, ((VirtualFunction*)*p)[18](p), 0);
}
