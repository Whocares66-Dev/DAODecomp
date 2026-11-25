#include "WorldDatabase.h"

class IdProxy {
public:
    virtual void unk0();
    virtual void unk4(unsigned int id);
};

// FUNCTION: 0x004D6610
int WorldDatabase::AddObjectWithId(void* proxy, int askedId)
{
    int result = -1;
    if (proxy != 0) {
        int poolIndex = 0;
        int id;
        if (askedId != -1) {
            id = askedId;
            poolIndex = 1;
            if ((unsigned int)askedId < idPoolGroup0->first || (unsigned int)askedId > idPoolGroup0->last) {
                if ((unsigned int)askedId >= idPoolGroup2->first && (unsigned int)askedId <= idPoolGroup2->last) {
                    poolIndex = 2;
                }
            } else {
                poolIndex = 0;
            }
            if (!TakeId(askedId, poolIndex)) {
                id = TakeNextId(poolIndex);
            }
        } else {
            id = TakeNextId(0);
        }
        ((IdProxy*)proxy)->unk4(id);
        insert(std::make_pair((unsigned int)id, (EC::WDObject*)proxy));
        result = id;
    }
    return result;
}
