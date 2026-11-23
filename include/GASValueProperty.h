#pragma once
#include "GRefCountBase.h"

struct GASValue { int data[3]; void FUN_00980E00(int value, int flag) throw(); };

struct GASValueProperty : public GRefCountBase<GASValueProperty> {
public:
    virtual ~GASValueProperty();
    GASValueProperty(int* param1, int* param2);
    GASValue value1;
    GASValue value2;
};


