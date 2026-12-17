#pragma once
// SyncAlign: the root-motion sync a CCCreature (+0x744, 0x10 bytes) keeps with
// a partner creature (constructor 0x007C1550). The record is allocated on first
// use (0x18 bytes).
#include "Math/Vector4f.h"
#include "Quaternion.h"
#include <Graphics/IAnimatableNode.h>

class CCCreature;

struct SyncRecord
{
    SyncRecord()
    {
        partner = 0;
        rate = 0.0f;
        partnerNode = 0;
        ownRootNode = 0;
        atGoal = 0;
        dwarfOffset = 1.0f;
        useNodes = 0;
    }
    CCCreature *partner;                    // +0x00: the creature this one syncs to
    Graphics::IAnimatableNode *partnerNode; // +0x04
    Graphics::IAnimatableNode *ownRootNode; // +0x08
    float rate;                             // +0x0C
    unsigned char atGoal, useNodes;         // +0x10, +0x11
    float dwarfOffset;                      // +0x14
};

class SyncAlign
{
  public:
    bool IsRatePositive();
    bool IsRateNegative();
    SyncAlign(CCCreature *owner);
    SyncRecord *GetRecord();
    void SetDwarfOffset(float value);
    static float s_dwarfOffset;
    void SetDwarfOffsetFromTable(unsigned int tableId, int rowId, unsigned int creatureId);
    void SetRate(float rate);
    void UpdateRecord();
    unsigned char StepToGoal(float, Math::Vector4f *, Quaternion *, Math::Vector4f *, Quaternion *, float,
                             Math::Vector4f *, Quaternion *);
    void ReverseIfPositive();
    void RefreshWithPartner();
    bool AreBothRatesStopped();
    void AttachRecord(unsigned char flag);
    void AdjustRootMotion(float, Math::Vector4f *, Quaternion *, Math::Vector4f *, Quaternion *);
    void StopPartnerRate();
    ~SyncAlign();
    int partnerId;      // +0x00
    int followerId;     // +0x04: the creature syncing to this one
    CCCreature *owner;  // +0x08
    SyncRecord *record; // +0x0C
};
