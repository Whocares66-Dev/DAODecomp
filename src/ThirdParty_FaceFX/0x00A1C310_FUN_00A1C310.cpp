struct FxItem;
struct FxArray {
    FxItem* data; int count; int capacity;
    ~FxArray();
};
struct FxArrElem { int a,b,c; ~FxArrElem(); };
struct FxArrOwner { int pad[4]; FxArrElem elems[0x800]; ~FxArrOwner(); };
void __fastcall FUN_00A1B690(FxArrOwner*);
extern void (__cdecl *DAT_00C1C080)(void*);
struct State { FxArray array; FxArrOwner owner; ~State(); };
// Clears the array and destroys the embedded owner.
// FUNCTION: 0x00A1C310
State::~State() {
    DAT_00C1C080(this);
    FUN_00A1B690(&owner);
    FxArray temp;
    FxItem* data = *(FxItem* volatile*)&array.data;
    *(FxItem* volatile*)&array.data = 0;
    int count = *(volatile int*)&array.count;
    *(volatile int*)&array.count = 0;
    int capacity = *(volatile int*)&array.capacity;
    temp.count = count;
    temp.data = data;
    temp.capacity = capacity;
    array.capacity = 0;
}


