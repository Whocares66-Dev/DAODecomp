struct TelemApiRef;
namespace DirtySDK
{
void TelemApiDestroy(TelemApiRef *);
}
struct FeslContainer
{
    void Remove(int);
};
extern FeslContainer *DAT_00C1DA20;
extern const int PTR_FUN_00AE1944, PTR_FUN_00AE1A8C, PTR_FUN_00AE199C, PTR_FUN_00AE1C50;
// These template tags identify observed interface vtables, not recovered class
// names.
template <const int &Table> struct FeslInterface;
template <> struct FeslInterface<PTR_FUN_00AE1944>
{
    virtual ~FeslInterface() throw()
    {
    }
};
template <> struct FeslInterface<PTR_FUN_00AE1A8C>
{
    virtual ~FeslInterface() throw()
    {
    }
    virtual void idle(unsigned) = 0;
};
template <> struct FeslInterface<PTR_FUN_00AE199C>
{
    virtual ~FeslInterface() throw()
    {
    }
    virtual void vf04() = 0;
};
struct FeslRegistry
{
    int unk0, unk4;
    FeslInterface<PTR_FUN_00AE1A8C> *listeners[16];
};
extern FeslRegistry *DAT_00C1D9E4;
template <const int &Table> struct FeslObject;
template <>
struct FeslObject<PTR_FUN_00AE1C50>
    : FeslInterface<PTR_FUN_00AE1944>, FeslInterface<PTR_FUN_00AE1A8C>, FeslInterface<PTR_FUN_00AE199C>
{
    virtual ~FeslObject() throw();
    virtual void idle(unsigned);
    virtual void vf04();
    TelemApiRef *unkC;
};
// Unregisters both interfaces and destroys the telemetry API instance.
// FUNCTION: 0x0041E4B0
FeslObject<PTR_FUN_00AE1C50>::~FeslObject() throw()
{
    FeslInterface<PTR_FUN_00AE1A8C> *listener = this;
    FeslInterface<PTR_FUN_00AE199C> *service = this;
    FeslRegistry *registry = DAT_00C1D9E4;
    int i = 0;
    do
    {
        if (registry->listeners[i] == listener)
        {
            registry->listeners[i] = 0;
            break;
        }
        ++i;
    } while (i < 16);
    DAT_00C1DA20->Remove((int)service);
    DirtySDK::TelemApiDestroy(unkC);
}
