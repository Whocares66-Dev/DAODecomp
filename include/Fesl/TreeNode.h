#pragma once

// Links and color for the null-leaf red-black tree used by FESL.
struct FeslTreeNode
{
    FeslTreeNode *left;
    FeslTreeNode *right;
    FeslTreeNode *parent;
    unsigned char color;
};

FeslTreeNode *FUN_004210E0(FeslTreeNode *node); // 0x004210E0
FeslTreeNode *FUN_00421120(FeslTreeNode *node); // 0x00421120
FeslTreeNode *FUN_00421160(FeslTreeNode *node,
                           FeslTreeNode *root); // 0x00421160
FeslTreeNode *FUN_004211B0(FeslTreeNode *node,
                           FeslTreeNode *root); // 0x004211B0
void FUN_00421200(FeslTreeNode *node, FeslTreeNode *parent, FeslTreeNode *head,
                  int left);                               // 0x00421200
void FUN_00425630(FeslTreeNode *node, FeslTreeNode *head); // 0x00425630
