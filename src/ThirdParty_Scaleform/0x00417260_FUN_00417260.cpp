struct FUN_00417030_Type
{
    int GetDifference();
};

class GSemaphoreWaitableIncrement
{
  public:
    char pad0[0x18];
    FUN_00417030_Type *acquire;
    int unk1C;

    bool vfunction2_for_GWaitable();
};

// Returns whether the wrapped acquire interface has reached the stored
// difference threshold.\n// FUNCTION: 0x00417260
bool GSemaphoreWaitableIncrement::vfunction2_for_GWaitable()
{
    if (acquire == 0)
        return false;
    return acquire->GetDifference() >= unk1C;
}