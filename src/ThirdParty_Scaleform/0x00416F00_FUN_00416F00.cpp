namespace ResultInterface {
    typedef struct {
        virtual void vf00();
        virtual void vf04();
        virtual bool vf08();
        virtual void vf0C();
    } Type;
}
namespace EntryInterface {
    typedef struct {
        virtual void vf00();
        virtual void vf04();
        virtual ResultInterface::Type* vf08();
    } Type;
}
// Finds the first entry whose returned object passes its test and invokes its action.
// FUNCTION: 0x00416F00
unsigned FUN_00416F00(EntryInterface::Type** entries, unsigned count)
{
    for (unsigned i = 0; i < count; ++i) {
        ResultInterface::Type* result = entries[i]->vf08();
        if (result->vf08()) {
            result->vf0C();
            return i;
        }
    }
    return (unsigned)-1;
}
