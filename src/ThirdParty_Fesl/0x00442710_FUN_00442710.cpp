namespace object_detail { typedef struct {
    virtual void unk00();
    virtual void unk04();
    virtual __int64 unk08();
} FeslObject; }
using object_detail::FeslObject;
namespace node_detail { typedef struct {
    virtual void unk00();
    virtual FeslObject* unk04();
    void* next;
} FeslNode; }
using node_detail::FeslNode;
typedef struct {
    char pad0[0x18];
    FeslNode* head;
    FeslObject* FUN_00442710(__int64 id);
} FeslContainer;
// Finds the first object in the list whose identifier matches a positive identifier.
// FUNCTION: 0x00442710
FeslObject* FeslContainer::FUN_00442710(__int64 id)
{
    FeslObject* result = 0;
    if (id <= 0) return result;
    {
        FeslNode* node = head;
        while (node && !result) {
            FeslObject* object = 0;

            if (node) {
                object = node->unk04();
                node = (FeslNode*)node->next;
            }
            if (object->unk08() == id)
                result = object;

        }
    }
    return result;
}








