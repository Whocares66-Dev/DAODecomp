// Forwards to 0x00422500 with a zero fourth argument; the class of both is unknown (the exe's caller passes it in ecx).
class FUN_00425DA0_Class {
public:
    void FUN_00422500(void* param, int index, void* data, int count);
    void FUN_00425DA0(void* param, int index, void* data);
};

// FUNCTION: 0x00425DA0
void FUN_00425DA0_Class::FUN_00425DA0(void* param, int index, void* data)
{
    FUN_00422500(param, index, data, 0);
}
