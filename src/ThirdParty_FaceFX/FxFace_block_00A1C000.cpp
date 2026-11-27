
struct FxName {
    void FUN_00A0F520(const char*, int, int);
};
struct FxCompiledFaceGraph {
    int unk0;
    int unk4;
    int unk8;
    void Initialize(const char*, int, int);
    void* Build(void*);
    void Store(void*);
};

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

struct Chain { Chain* FUN_00A0E3C0(int value); };
// Forwards four successive offsets through the returned chain object.

struct FaceFXObject { FaceFXObject* FUN_00A0E3C0(int value); };
// Repeatedly applies the operation to the returned object.

struct VecLike { float x, y, z, w; int unk10; VecLike* FUN_00A1C590(float,float,float,float); };
// Initializes four float components and clears the following field.

struct FUN_00A1C5C0
{
    float x;
    float y;
    float z;
    float w;
    int unk10;
    FUN_00A1C5C0& operator=(const FUN_00A1C5C0& other);
};

// Copies four float components and the trailing 32-bit field.

struct FaceFxCopy20 {
    float unk0;
    float unk4;
    float unk8;
    float unkC;
    int unk10;
    FaceFxCopy20& operator=(const FaceFxCopy20& other);
};

typedef struct {
    void FUN_00A0E2E0(int*);
    void* FUN_00A0E3C0(int*);
} Obj;
// Initializes a four-value chain and returns the object.

// From src/ThirdParty_FaceFX/0x00A1C310_FUN_00A1C310.cpp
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
