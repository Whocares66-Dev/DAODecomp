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

// From src/ThirdParty_Fesl/0x00420B40_FUN_00420B40.cpp
// FUNCTION: 0x00420B40
unsigned char FeslObject::FUN_00420B40(unsigned int* out)
{
    if (out != 0 && unkB8 != 0) {
        out[0] = unkB0;
        out[1] = unkB4;
    }
    return unkB8;
}

// From src/ThirdParty_Fesl/0x00420E20_FUN_00420E20.cpp
// FUNCTION: 0x00420E20
void __fastcall FUN_00420E20(FeslList* list) {
    if (list->head) {
        FeslNode* next = list->head->next;
        if (!DAT_00C1D9E0) printf("no FESL allocator defined\n");
        DAT_00C1D9E0->Free(list->head, 0);
        list->head = next;
        if (!next) list->tail = 0;
        --list->count;
    }
}

// From src/ThirdParty_Fesl/0x00420FF0_FUN_00420FF0.cpp
// FUNCTION: 0x00420FF0
bool FUN_00420FF0::Add(unsigned a, unsigned b, unsigned c, unsigned d, unsigned e, unsigned f, unsigned g, unsigned h) {
    if (count == -1) {
        count = 0;
    } else if (count < 10) {
    } else {
        return false;
    }
    records[count].arg1 = a;
    int i = count;
    records[i].sub.a = b;
    Sub* s = &records[i].sub;
    s->b = c;
    s->c = d;
    s->d = e;
    s->e = f;
    s->f = g;
    records[count].arg8 = h;
    ++count;
    return true;
}

// From src/ThirdParty_Fesl/0x00421060_FUN_00421060.cpp
// FUNCTION: 0x00421060
void FUN_00421060(const char* message)
{
    OutputDebugStringA(message);
    __debugbreak();
    __assume(0);
}

// From src/ThirdParty_Fesl/0x00421120_FUN_00421120.cpp
// FUNCTION: 0x00421120
TreeNode* FUN_00421120(TreeNode* node)
{
    TreeNode* parent = node->parent;
    if (parent->parent == node && node->color == 0)
        return node->left;

    TreeNode* r = node->right;
    if (r != 0) {
        while (r->left != 0)
            r = r->left;
        return r;
    }
    TreeNode* p;
    p = node->parent;
    if (node == p->right) {
        do {
            node = p;
            p = p->parent;
        } while (node == p->right);
    }
    return p;
}

// From src/ThirdParty_Fesl/0x00421160_FUN_00421160.cpp
// FUNCTION: 0x00421160
Node* FUN_00421160(Node* node, Node* root) {
    Node* child = node->left;
    node->left = child->right;
    if (child->right) child->right->parent = node;
    child->parent = node->parent;
    if (node == root) root = child;
    else if (node == node->parent->right) node->parent->right = child;
    else node->parent->left = child;
    child->right = node;
    node->parent = child;
    return root;
}

// From src/ThirdParty_Fesl/0x00421200_FUN_00421200.cpp
// FUNCTION: 0x00421200
void FUN_00421200(FeslTreeNode* node, FeslTreeNode* parent, FeslTreeNode* head, int left) {
    node->parent = parent;
    node->left = 0;
    node->right = 0;
    node->color = 0;
    if (!left) {
        parent->right = node;
        if (parent == head) {
            head->parent = node;
            head->left = node;
        } else if (parent == head->right) head->right = node;
    } else {
        parent->left = node;
        if (parent == head->left) head->left = node;
    }
    while (node != head->parent && node->parent->color == 0) {
        FeslTreeNode* p = node->parent;
        FeslTreeNode* grand = p->parent;
        if (p == grand->right) {
            FeslTreeNode* uncle = grand->left;
            if (uncle && uncle->color == 0) {
                p->color = 1;
                uncle->color = 1;
                grand->color = 0;
                node = grand;
            } else {
                if (node == p->left) {
                    FeslTreeNode* root = head->parent;
                    node = node->parent;
                    RotateRight(node, root);
                    head->parent = root;
                }
                node->parent->color = 1;
                grand->color = 0;
                FeslTreeNode* root = head->parent;
                RotateLeft(grand, root);
                head->parent = root;
            }
        } else {
            FeslTreeNode* uncle = grand->right;
            if (uncle && uncle->color == 0) {
                p->color = 1;
                uncle->color = 1;
                grand->color = 0;
                node = grand;
            } else {
                if (node == p->right) {
                    FeslTreeNode* root = head->parent;
                    node = node->parent;
                    RotateLeft(node, root);
                    head->parent = root;
                }
                node->parent->color = 1;
                grand->color = 0;
                FeslTreeNode* root = head->parent;
                RotateRight(grand, root);
                head->parent = root;
            }
        }
    }
    head->parent->color = 1;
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

// From src/ThirdParty_Fesl/0x00421500_FUN_00421500.cpp
// FUNCTION: 0x00421500
FESLBuffer::FESLBuffer(int* param_1)
{
    int value = *param_1;
    unsigned* p = (unsigned*)((value + 3) & 0xfffffffc);
    first = p;
    unsigned* limit = (unsigned*)(value + 0x364);
    while (p < limit) {
        *p = (unsigned)(p + 7);
        p += 7;
    }
    *p = 0;
    begin = (void*)value;
    end = (void*)(value + 0x380);
    stride = 0x1c;
}

// From src/ThirdParty_Fesl/0x004216B0_FUN_004216B0.cpp
// FUNCTION: 0x004216B0
void FUN_004216B0() {
 if (!DAT_00c1d9ec) {
  DAT_00bf14a4 = DAT_00bf1004; DAT_00bf14a8 = "NuLogin"; DAT_00bf14ac = 0;
  DAT_00bf14b0 = DAT_00bf1004; DAT_00bf14b4 = "NuAddAccount"; DAT_00bf14b8 = 0;
  DAT_00bf14bc = DAT_00bf1004; DAT_00bf14c0 = "NuAddPersona"; DAT_00bf14c4 = 0;
  DAT_00bf14c8 = DAT_00bf1004; DAT_00bf14cc = "NuDisablePersona"; DAT_00bf14d0 = 0;
  DAT_00bf14d4 = DAT_00bf1004; DAT_00bf14d8 = "GetCountryList"; DAT_00bf14dc = 0;
  DAT_00bf14e0 = DAT_00bf1004; DAT_00bf14e4 = "NuGetTos"; DAT_00bf14e8 = 0;
  DAT_00bf14ec = DAT_00bf1004; DAT_00bf14f0 = "NuCreateEncryptedToken"; DAT_00bf14f4 = 0;
  DAT_00bf14f8 = DAT_00bf1004; DAT_00bf14fc = "NuSuggestPersonas"; DAT_00bf1500 = 0;
  DAT_00bf1504 = DAT_00bf1004; DAT_00bf1508 = "NuLoginPersona"; DAT_00bf150c = 0;
  DAT_00bf1510 = DAT_00bf1004; DAT_00bf1514 = "NuUpdatePassword"; DAT_00bf1518 = 0;
  DAT_00bf151c = DAT_00bf1004; DAT_00bf1520 = "NuGetAccount"; DAT_00bf1524 = 0;
  DAT_00bf1528 = DAT_00bf1004; DAT_00bf152c = "NuGetAccountByNuid"; DAT_00bf1530 = 0;
  DAT_00bf1534 = DAT_00bf1004; DAT_00bf1538 = "NuGetAccountByPS3Ticket"; DAT_00bf153c = 0;
  DAT_00bf1540 = DAT_00bf1004; DAT_00bf1544 = "NuGetPersonas"; DAT_00bf1548 = 0;
  DAT_00bf154c = DAT_00bf1004; DAT_00bf1550 = "NuUpdateAccount"; DAT_00bf1554 = 0;
  DAT_00bf1558 = DAT_00bf1004; DAT_00bf155c = "GameSpyPreAuth"; DAT_00bf1560 = 0;
  DAT_00bf1564 = DAT_00bf1004; DAT_00bf1568 = "NuXBL360Login"; DAT_00bf156c = 0;
  DAT_00bf1570 = DAT_00bf1004; DAT_00bf1574 = "NuXBL360AddAccount"; DAT_00bf1578 = 0;
  DAT_00bf157c = DAT_00bf1004; DAT_00bf1580 = "NuPS3Login"; DAT_00bf1584 = 0;
  DAT_00bf1588 = DAT_00bf1004; DAT_00bf158c = "NuPS3AddAccount"; DAT_00bf1590 = 0;
  DAT_00bf1594 = DAT_00bf1004; DAT_00bf1598 = "TransactionException"; DAT_00bf159c = 0;
  DAT_00bf15a0 = DAT_00bf1004; DAT_00bf15a4 = "NuLookupUserInfo"; DAT_00bf15a8 = 0;
  DAT_00bf15ac = DAT_00bf1004; DAT_00bf15b0 = "NuSearchOwners"; DAT_00bf15b4 = 0;
  DAT_00bf15b8 = DAT_00bf1004; DAT_00bf15bc = "GetTelemetryToken"; DAT_00bf15c0 = 0;
  DAT_00bf15c4 = DAT_00bf1004; DAT_00bf15c8 = "NuGetEntitlements"; DAT_00bf15cc = 0;
  DAT_00bf15d0 = DAT_00bf1004; DAT_00bf15d4 = "NuGetEntitlementCount"; DAT_00bf15d8 = 0;
  DAT_00bf15dc = DAT_00bf1004; DAT_00bf15e0 = "NuEntitleGame"; DAT_00bf15e4 = 0;
  DAT_00bf15e8 = DAT_00bf1004; DAT_00bf15ec = "NuEntitleUser"; DAT_00bf15f0 = 0;
  DAT_00bf15f4 = DAT_00bf1004; DAT_00bf15f8 = "GetLockerURL"; DAT_00bf15fc = 0;
  DAT_00c1d9ec = 1;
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
