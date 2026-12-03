#pragma once
#include "AddInRecord.h"

// The sort in LoadAddIns passes a one-byte comparison object by value.
struct AddInRecordPriorityLess
{
    bool operator()(AddInRecord left, AddInRecord right) const
    {
        return left.sortKey < right.sortKey;
    }
};
