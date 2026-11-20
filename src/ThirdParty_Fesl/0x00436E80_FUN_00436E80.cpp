// Returns true when the object from FUN_0041E260 has virtual type 5 or 4.
struct FeslObj { virtual void v0(); virtual void v1(); virtual int GetType(); };
FeslObj* FUN_0041E260();

// FUNCTION: 0x00436E80
bool FUN_00436E80()
{
    if (FUN_0041E260()) {
        if (FUN_0041E260()->GetType() == 5 || FUN_0041E260()->GetType() == 4)
            return true;
    }
    return false;
}
