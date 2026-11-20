class GASParam {
public:
    void FUN_00980E00(int*, int);
};
class GASSuperObject {
public:
    int pad[11];
    int field_2C;
    GASParam* vfunction17(GASParam* param, void*);
};
// FUNCTION: 0x00939CB0
GASParam* GASSuperObject::vfunction17(GASParam* param, void*)
{
    param->FUN_00980E00(&field_2C, 0);
    return param;
}

