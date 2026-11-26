#pragma once
// OC3Ent::Face::FxActor: 0x60A4 bytes (from FxClass registration at 0x00A0B410).
// Base: FxNamedObject (RTTI: FxNamedObject, FxObject, FxUseAllocator).
// Vftable 0x00B572CC: slot 0 0x00A0B520, slot 1 0x00A0B540, slot 2 0x00A0B4A0 (scalar deleting dtor), slot 3 0x00A0AD00 (Serialize).
#include "OC3Ent/Face/FxNamedObject.h"
#include "OC3Ent/Face/FxMasterBoneList.h"
#include "OC3Ent/Face/FxFaceGraph.h"
#include "OC3Ent/Face/FxAnimGroup.h"
#include "OC3Ent/Face/FxAnimGroupNode.h"
#include "OC3Ent/Face/FxActorInstance.h"
#include "OC3Ent/Face/FxPhonemeMap.h"

namespace OC3Ent {
namespace Face {

void* __cdecl FxAlloc(unsigned int);
void __cdecl FxFree(void*, unsigned int);

struct FxActorInstanceListNode {
    FxActorInstance* item;
    FxActorInstanceListNode* next;
    FxActorInstanceListNode* prev;
    FxActorInstanceListNode() : next(0), prev(0) {}
};

class FxActorInstanceList {
public:
    struct Iterator {
        FxActorInstanceListNode* node;
        __forceinline Iterator(FxActorInstanceListNode* n) : node(n) {}
        __forceinline FxActorInstance*& operator*() { return node->item; }
        __forceinline Iterator& operator++() { node = node->next; return *this; }
        __forceinline bool operator!=(const Iterator& other) const { return node != other.node; }
    };

    FxActorInstanceListNode* head;
    unsigned int count;

    __forceinline void AllocHead() {
        FxActorInstanceListNode* n = (FxActorInstanceListNode*)FxAlloc(sizeof(FxActorInstanceListNode));
        head = n;
        if (n) {
            n->next = 0;
            n->prev = 0;
        }
        head->next = head;
        head->prev = head;
    }
    __forceinline Iterator Begin() {
        if (!head) AllocHead();
        return Iterator(head->next);
    }
    __forceinline Iterator End() {
        if (!head) AllocHead();
        return Iterator(head);
    }

    __forceinline void Clear() {
        if (head) {
            FxActorInstanceListNode* cur = head->next;
            while (cur != head) {
                FxActorInstanceListNode* n = cur;
                cur = cur->next;
                FxFree(n, sizeof(FxActorInstanceListNode));
            }
            FxFree(head, sizeof(FxActorInstanceListNode));
            head = 0;
            count = 0;
        }
    }

    __forceinline ~FxActorInstanceList() {
        Clear();
    }
};

class FxCompiledFaceGraph {
public:
    char pad[0x601C];
    ~FxCompiledFaceGraph();  // 0x00A1C310
};

class FxAnimGroupArray {
public:
    char pad[0xC];
    ~FxAnimGroupArray();  // 0x00A0A240
};

class FxAnimGroupList {
public:
    FxAnimGroupNode* head;
    unsigned int count;
    void Clear();  // 0x00A0A8D0
    __forceinline ~FxAnimGroupList() {
        Clear();
        if (head) {
            head->~FxAnimGroupNode();
            FxFree(head, sizeof(FxAnimGroupNode));
            head = 0;
        }
    }
};

class FxArchive;

class FxActor : public FxNamedObject {
public:
    char unk8;                         // +0x08
    char unk9;                         // +0x09
    char padA[2];                      // +0x0A
    FxMasterBoneList bones;            // +0x0C
    FxFaceGraph graph;                 // +0x1C
    FxCompiledFaceGraph compiled;      // +0x3C
    FxAnimGroup defaultGroup;          // +0x6058
    FxAnimGroupArray animGroups;       // +0x606C
    FxAnimGroupList animGroupList;     // +0x6078
    FxActorInstanceList instances;     // +0x6080
    FxPhonemeMap phonemeMap;           // +0x6088

    FxActor();                         // 0x00A0AF20
    virtual ~FxActor();                // body 0x00A0B010, deleting 0x00A0B4A0
    virtual void Serialize(FxArchive& arc);  // 0x00A0AD00
};

typedef char FxActor_size[sizeof(FxActor) == 0x60A4 ? 1 : -1];

}
}
