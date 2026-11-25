#include "WorldDatabase.h"

// FUNCTION: 0x004D5DC0
int WorldDatabase::TakeNextId(int poolIndex)
{
    int result = -1;
    IdPool* pool = (&idPoolGroup0)[poolIndex];
    if (pool != 0) {
        pool->lastGiven = pool->lastGiven + 1;
        if (pool->lastGiven >= pool->last) {
            pool->wrapped = 1;
            pool->lastGiven = pool->first - 1;
        }
        if (pool->wrapped == 0) {
            result = pool->lastGiven;
        } else {
        unsigned int start = pool->lastGiven;
        unsigned int key = start;
        while (*Find(key) != 0) {
            key = key + 1;
            if (key >= 0xffffffff) {
                key = pool->first - 1;
            }
            if (key == start) {
                return -1;
            }
            pool->lastGiven = key;
        }
        return key;
        }
    }
    return result;
}
