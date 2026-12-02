#pragma once
#include "AddInRecord.h"

// The sort in LoadAddIns passes a one-byte comparison object by value.
struct AddInRecordPriorityLess
{
    __forceinline bool operator()(const AddInRecord &left, const AddInRecord &right) const
    {
        return left < right;
    }
};
