#include <stdio.h>
#include <windows.h>

extern char DAT_00c1d9ec;
extern void* DAT_00bf1004;
extern void* DAT_00bf14a4; extern const char* DAT_00bf14a8; extern int DAT_00bf14ac;
extern void* DAT_00bf14b0; extern const char* DAT_00bf14b4; extern int DAT_00bf14b8;
extern void* DAT_00bf14bc; extern const char* DAT_00bf14c0; extern int DAT_00bf14c4;
extern void* DAT_00bf14c8; extern const char* DAT_00bf14cc; extern int DAT_00bf14d0;
extern void* DAT_00bf14d4; extern const char* DAT_00bf14d8; extern int DAT_00bf14dc;
extern void* DAT_00bf14e0; extern const char* DAT_00bf14e4; extern int DAT_00bf14e8;
extern void* DAT_00bf14ec; extern const char* DAT_00bf14f0; extern int DAT_00bf14f4;
extern void* DAT_00bf14f8; extern const char* DAT_00bf14fc; extern int DAT_00bf1500;
extern void* DAT_00bf1504; extern const char* DAT_00bf1508; extern int DAT_00bf150c;
extern void* DAT_00bf1510; extern const char* DAT_00bf1514; extern int DAT_00bf1518;
extern void* DAT_00bf151c; extern const char* DAT_00bf1520; extern int DAT_00bf1524;
extern void* DAT_00bf1528; extern const char* DAT_00bf152c; extern int DAT_00bf1530;
extern void* DAT_00bf1534; extern const char* DAT_00bf1538; extern int DAT_00bf153c;
extern void* DAT_00bf1540; extern const char* DAT_00bf1544; extern int DAT_00bf1548;
extern void* DAT_00bf154c; extern const char* DAT_00bf1550; extern int DAT_00bf1554;
extern void* DAT_00bf1558; extern const char* DAT_00bf155c; extern int DAT_00bf1560;
extern void* DAT_00bf1564; extern const char* DAT_00bf1568; extern int DAT_00bf156c;
extern void* DAT_00bf1570; extern const char* DAT_00bf1574; extern int DAT_00bf1578;
extern void* DAT_00bf157c; extern const char* DAT_00bf1580; extern int DAT_00bf1584;
extern void* DAT_00bf1588; extern const char* DAT_00bf158c; extern int DAT_00bf1590;
extern void* DAT_00bf1594; extern const char* DAT_00bf1598; extern int DAT_00bf159c;
extern void* DAT_00bf15a0; extern const char* DAT_00bf15a4; extern int DAT_00bf15a8;
extern void* DAT_00bf15ac; extern const char* DAT_00bf15b0; extern int DAT_00bf15b4;
extern void* DAT_00bf15b8; extern const char* DAT_00bf15bc; extern int DAT_00bf15c0;
extern void* DAT_00bf15c4; extern const char* DAT_00bf15c8; extern int DAT_00bf15cc;
extern void* DAT_00bf15d0; extern const char* DAT_00bf15d4; extern int DAT_00bf15d8;
extern void* DAT_00bf15dc; extern const char* DAT_00bf15e0; extern int DAT_00bf15e4;
extern void* DAT_00bf15e8; extern const char* DAT_00bf15ec; extern int DAT_00bf15f0;
extern void* DAT_00bf15f4; extern const char* DAT_00bf15f8; extern int DAT_00bf15fc;

extern int* DAT_00BF1490;
struct FeslContext { int FUN_0041FC40(int value); };
namespace DirtySDK { int TagFieldGetNumber(int value, int zero); }

struct FeslObject {
    int pad[44];
    int unkB0;
    int unkB4;
    unsigned char unkB8;

    unsigned char FUN_00420B40(unsigned int* out);
};

// Copies the two stored words to out when the status byte is set, then returns it.

struct FeslNode { FeslNode* next; };
struct FeslAllocator {
    virtual void f0(); virtual void f4(); virtual void f8(); virtual void fC();
    virtual void f10(); virtual void f14(); virtual void f18(); virtual void f1C();
    virtual void Free(void*, int);
};
extern FeslAllocator* DAT_00C1D9E0;
struct FeslList { int count; FeslNode* head; FeslNode* tail; };
// Removes and frees the first node of a list.

struct Sub {
    unsigned a, b, c, d, e, f;
};
struct Record {
    int count;
    unsigned arg1;
    unsigned arg8;
    int pad0C[4];
    Sub sub;
    int pad34[6];
};
struct FUN_00420FF0 {
    union { int count; Record records[10]; };
    bool Add(unsigned a, unsigned b, unsigned c, unsigned d, unsigned e, unsigned f, unsigned g, unsigned h);
};

extern "C" void __cdecl __debugbreak();
#pragma intrinsic(__debugbreak)

// Outputs a debug message and breaks into the debugger.

struct TreeNode {
    TreeNode* left;
    TreeNode* right;
    TreeNode* parent;
    unsigned char color;
};

// Returns the next node in an ordered tree traversal.

struct Node { Node* left; Node* right; Node* parent; };
// Rotates a node with its left child and returns the updated root.

struct FeslTreeNode {
    FeslTreeNode* left;
    FeslTreeNode* right;
    FeslTreeNode* parent;
    unsigned char color;
};

static __forceinline void RotateLeft(FeslTreeNode* node, FeslTreeNode*& root) {
    FeslTreeNode* child = node->right;
    node->right = child->left;
    if (child->left) child->left->parent = node;
    child->parent = node->parent;
    if (node == root) root = child;
    else if (node == node->parent->left) node->parent->left = child;
    else node->parent->right = child;
    child->left = node;
    node->parent = child;
}
static __forceinline void RotateRight(FeslTreeNode* node, FeslTreeNode*& root) {
    FeslTreeNode* child = node->left;
    node->left = child->right;
    if (child->right) child->right->parent = node;
    child->parent = node->parent;
    if (node == root) root = child;
    else if (node == node->parent->right) node->parent->right = child;
    else node->parent->left = child;
    child->right = node;
    node->parent = child;
}
// Inserts and balances a red-black tree node.

// Calls the callback at +0 with (this, a, b), else the callback at +8 with (a, b).
struct FeslCallback {
    void (__cdecl *selfFn)(FeslCallback*, int, int);
    int unk4;
    void (__cdecl *plainFn)(int, int);

    void FUN_004213E0(int a, int b);
};

struct FESLBuffer {
    void* first;
    int pad4;
    void* begin;
    void* end;
    int stride;
    FESLBuffer(int* param_1);
};

// Constructs a linked free list over the supplied buffer.

struct TagField { int FUN_0041FC40(const char* name); };
namespace DirtySDK { int TagFieldGetNumber(int value, int defaultValue); }
struct CountryList {
    TagField* field;
    int unk4;
    int number;
    CountryList* FUN_00421930(TagField*);
};
// Initializes the countryList.[] number.

// From src/ThirdParty_Fesl/0x00420A30_FUN_00420A30.cpp
// FUNCTION: 0x00420A30
int __stdcall FUN_00420A30(int param_1)
{
    FeslContext* context = (FeslContext*)param_1;
    int value = context->FUN_0041FC40((int)DAT_00BF1490);
    if (value != 0)
        return DirtySDK::TagFieldGetNumber(value, 0);
    return 0;
}

// From src/ThirdParty_Fesl/0x00421060_FUN_00421060.cpp
// FUNCTION: 0x00421060
void FUN_00421060(const char* message)
{
    OutputDebugStringA(message);
    __debugbreak();
    __assume(0);
}

// From src/ThirdParty_Fesl/0x004213E0_FUN_004213E0.cpp
// FUNCTION: 0x004213E0
void FeslCallback::FUN_004213E0(int a, int b)
{
    if (selfFn) {
        selfFn(this, a, b);
        return;
    }
    if (plainFn) {
        plainFn(a, b);
    }
}

// From src/ThirdParty_Fesl/0x00421930_FUN_00421930.cpp
// FUNCTION: 0x00421930
CountryList* CountryList::FUN_00421930(TagField* field) {
    this->field = field;
    int value = field->FUN_0041FC40("countryList.[]");
    number = value ? DirtySDK::TagFieldGetNumber(value, 0) : 0;
    unk4 = 0;
    return this;
}
