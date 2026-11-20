struct ScaleformObject {
    unsigned char type;
    void FUN_00980BA0(void* object, unsigned char flags);
    void FUN_00980E00(void* object, unsigned char flags);
    ScaleformObject* FUN_00982CD0(ScaleformObject* param);
};
// FUNCTION: 0x00982CD0
ScaleformObject* ScaleformObject::FUN_00982CD0(ScaleformObject* param)
{
    if (type == 0x0c)
        param->FUN_00980E00((char*)this + 4, 0);
    else
        param->FUN_00980BA0(0, 0);
    return param;
}

