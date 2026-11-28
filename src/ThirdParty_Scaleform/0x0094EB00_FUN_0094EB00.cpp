class ScaleformTarget;
struct Dispatch;
struct Result
{
    int unk0, unk4;
    Dispatch *unk8;
};
struct Dispatch
{
    void(__thiscall *first)(Result *);
    void(__fastcall *second)(Result *, int);
};
class ScaleformOwner
{
  public:
    Result *Method(ScaleformTarget *);
};
class ScaleformTarget
{
  public:
    char pad0[0xacc];
    ScaleformOwner *unkACC;
    Result *FUN_0094EB00();
};
// Looks up an object and invokes its two dispatch entries.
// FUNCTION: 0x0094EB00
Result *ScaleformTarget::FUN_0094EB00()
{
    if (unkACC)
    {
        Result *result = unkACC->Method(this);
        if (result)
        {
            result->unk8->first(result);
            result->unk8->second(result, 0);
            return result;
        }
    }
    return 0;
}
