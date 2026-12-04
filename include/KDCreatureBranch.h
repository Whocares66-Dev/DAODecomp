#pragma once

#include <string.h>

#include "IKDNode.h"

struct NodeMask8
{
    unsigned int v[8];
    __forceinline unsigned int &operator[](int i)
    {
        return v[i];
    }
    __forceinline unsigned int *operator+(int i)
    {
        return v + i;
    }
};

class KDCreatureBranch : public IKDNode
{
  public:
    virtual ~KDCreatureBranch()
    {
        right = 0;
        left = 0;
    } // slot 0, 0x0067E3F0
    virtual int vf04(); /* override slot 1, not yet matched */
    void GetSplit(int *outAxis, float *outSplit) const;
    KDCreatureBranch() throw();
    NodeMask8 *GetNodeMasks(NodeMask8 *out, void *node);
    void Set(void *param_1, void *param_2, int param_3, float param_4);

    void *left;
    void *right;        // +0x8
    float split;        // +0xC
    int axis;           // +0x10
    char pad_0014[0x4]; // +0x14 unproven
    unsigned int roomMask[8];
};
