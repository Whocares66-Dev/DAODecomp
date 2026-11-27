#include <string.h>
#include "OC3Ent/Face/FxString.h"  // verified class header (tools/adopt.py)

namespace OC3Ent { namespace Face { void __cdecl FxFree(void*, unsigned); class FxName { public: ~FxName(); }; class FxObject { public: virtual ~FxObject(); }; class FxNamedObject : public FxObject { public: FxName name; virtual ~FxNamedObject(); }; } }
struct Array;
void __fastcall FUN_00A14080(Array*);
void __fastcall FUN_00A140E0(void*);
struct Array { void* data; unsigned capacity, size; ~Array() { FUN_00A14080(this); } };
struct Array2 { void* data; unsigned capacity, size; ~Array2() { FUN_00A140E0(this); } };
struct Array3 { void* data; unsigned capacity, size; ~Array3() { OC3Ent::Face::FxFree(data, capacity * 4); data=0; size=0; capacity=0; } };
namespace OC3Ent { namespace Face {
class FxFaceGraphNode : public FxNamedObject { public: int pad[5]; Array a; Array3 b; int pad34; Array2 c; virtual ~FxFaceGraphNode(); };
} }
// Destroys the node's arrays and base object.

// best attempt, score 8 (0 = match), Claude Sonnet (subscription): Score 8, 0 bytes differ: code is byte-identical. Source: new (param_1) OC3Ent::Face::FxBone(); (placement new gives the EH/GS frame, state slot and null check). Only 2 reference problems remain: _ehhandler$?FUN_00A14BB0 (0xac98f1) and _ehfuncinfo (0xbe4f7c) are unnamed in the address library, so the name check fails. Checker/library issue, not code: should be accepted as MATCH once EH handler/funcinfo names are exempt or named. Try recheck.py.
namespace OC3Ent { namespace Face {
    class FxBone {
    public:
        FxBone();
    };
}}
inline void* operator new(unsigned, void* p) { return p; }
inline void operator delete(void*, void*) {}

// Constructs an FxBone in place (placement new).

namespace OC3Ent { namespace Face {
class FxBonePoseNode {
public:
    ~FxBonePoseNode();
    FxBonePoseNode* vfunction3(unsigned char flags);
};
void FxFree(void* p, int size);
}}

namespace OC3Ent { namespace Face {
void* __cdecl FxAlloc(unsigned int);
class FxObject;
class FxClass {
public:
 int unk0[6];
 static void* operator new(unsigned int n) { return FxAlloc(n); }
 static void operator delete(void*, unsigned int);
 FxClass(const char*, FxClass*, int, int, FxObject* (__cdecl*)());
};
} }
extern OC3Ent::Face::FxClass* DAT_00C4BDB0;
OC3Ent::Face::FxClass* FUN_00A13DB0();
OC3Ent::Face::FxObject* __cdecl FUN_00A15080();
// Creates class metadata for FxBonePoseNode.

namespace OC3Ent { namespace Face { void* __cdecl FxAlloc(unsigned int); } }
struct Src { unsigned int* data; int unk4; unsigned count; };
struct FxArray { unsigned int* data; unsigned count; unsigned index; void* FUN_00A156C0(Src*); };
// Allocates storage and copies the source elements into it.

namespace OC3Ent { namespace Face { void FxFree(void*, int); } }

void FUN_00A15960(void*, void*);
namespace OC3Ent { namespace Face { void FxFree(void*, unsigned); } }

// Clears the face buffer after releasing its allocated ranges.

// best attempt, score 8 (0 = match), GPT-6.1 Sol (Codex): Best score 13: one SIB byte differs at +0x57 (original [edx+esi], compiled [esi+edx]); infinite loop with insertion in the end-test branch fixed all later body differences (44 to 13). Reversed indexing, integer and signed pointer arithmetic, restrict, unsigned byte cast, signed index, forceinline helpers in both parameter orders, and split hash arithmetic left the SIB unchanged. Nonvolatile text changes loop code. Unsigned return worsened score to 48; break-if layout to 179. One common-result trial failed compilation. Suspect compiler operand ordering. TOOL: checker says original size 73 although full listing covers 320 bytes across split ranges, and reports unnamed EH handler at 0x00AC9380 and funcinfo at 0x00BE4A78 as name errors.
namespace OC3Ent { namespace Face {
void __cdecl FxFree(void*, unsigned);

} }
struct FaceText { char* data; unsigned capacity, length; FaceText& FUN_00A08C90(const FaceText&); FaceText(const FaceText& x) { FUN_00A08C90(x); } ~FaceText() { OC3Ent::Face::FxFree(data, capacity); } };
struct Entry { FaceText text; unsigned value; Entry(const FaceText& x, unsigned* v) : text(x), value(*v) {} };
struct Bucket { Entry* data; unsigned capacity, length; void FUN_00A15D40(const Entry&); };
bool __cdecl FUN_00A08DE0(unsigned*, const char*);
struct FaceHash { unsigned count, unk4, collisions, duplicates; Bucket buckets[2048]; bool FUN_00A16010(const char*, unsigned*); };
// Inserts a string and value into a hash bucket unless it is already present.

namespace OC3Ent { namespace Face {
class FxPhonemeMap {
public:
    ~FxPhonemeMap();
    FxPhonemeMap* vfunction3(unsigned char flags);
};
void FxFree(void* p, int size);
}}

// Calls the base vfunction7, then (if the node has a range) sets its two float offsets from hi - lo.
struct FxRange {
    int pad0[4];
    float lo;      // +0x10
    float hi;      // +0x14
};
struct FxEntry {
    int pad0[3];
    FxRange* range;   // +0x0c
};
struct FxFaceGraphNode {
    int pad0[7];
    FxEntry* entry;   // +0x1c
    int unk20;
    int unk24;
    bool vfunction7(int value);
};
struct FxDeltaNode : FxFaceGraphNode {
    void FUN_00A13E40(float value);   // 0x00A13E40: writes +0x10
    void FUN_00A13E50(float value);   // 0x00A13E50: writes +0x14
    bool vfunction7(int value);
};

// From src/ThirdParty_FaceFX/0x00A16010_FUN_00A16010.cpp
// FUNCTION: 0x00A16010
bool FaceHash::FUN_00A16010(const char* text, unsigned* value) {
    unsigned hash = 0x1505;
    unsigned len = strlen(text);
    for (unsigned i = 0; i < len; ++i) hash = hash * 33 + text[i];
    Bucket& bucket = buckets[hash & 0x7ff];
    Entry* p = bucket.data;
    Entry* end = p + bucket.length;
    for (;;) {
    if (p == end) {
    if (bucket.length) ++collisions;
    ++count;
    OC3Ent::Face::FxString str(text, 0xffffffff);
    Entry e(*(FaceText*)&str, value);
    bucket.FUN_00A15D40(e);
    return 1;
    }
    if (FUN_00A08DE0((unsigned*)&p->text, text)) { ++duplicates; return 0; }
    ++p;
    }
}
