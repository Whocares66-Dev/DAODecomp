struct FUN_00425240_Data {
    int pad0[7];
    unsigned int unk1C;
};

// FUNCTION: 0x00425240
unsigned int __stdcall FUN_00425240(FUN_00425240_Data* data)
{
    return data->unk1C & 0x00ffffff;
}

