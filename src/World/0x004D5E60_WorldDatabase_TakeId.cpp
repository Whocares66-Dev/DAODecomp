#include "WorldDatabase.h"
// FUNCTION: 0x004D5E60
bool WorldDatabase::TakeId(unsigned int id, int group)
{
    bool result = false;
    IdPool* pool = (&idPoolGroup0)[group];
    if (pool != 0) {
        if (id > pool->lastGiven && pool->wrapped == result) {
            pool->lastGiven = id;
            result = true;
        } else if (*Find(id) == 0) {
            if (id > pool->lastGiven) {
                pool->lastGiven = id;
            }
            result = true;
        }
    }
    return result;
}
