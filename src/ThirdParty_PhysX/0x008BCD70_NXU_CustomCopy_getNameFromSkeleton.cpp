namespace NXU {
typedef struct { int pad0[10]; const char* name; int pad2c; void* skeleton; } SkeletonEntry;
typedef struct { int pad0[24]; SkeletonEntry** first; SkeletonEntry** volatile last; } Collection;
class CustomCopy {
public:
    Collection* collection;
    const char* getNameFromSkeleton(void* skeleton);
};
}
// FUNCTION: 0x008BCD70
const char* NXU::CustomCopy::getNameFromSkeleton(void* skeleton)
{
    const char* result = 0;
    Collection* c = collection;
    if (c && skeleton) {
        unsigned int i = 0;
        if (i < (unsigned int)(c->last - c->first)) {
            SkeletonEntry** p = *(SkeletonEntry** volatile*)&c->first;
            do {
                SkeletonEntry* entry = *p;
                if (entry->skeleton == skeleton) {
                    result = entry->name;
                    break;
                }
                ++i;
                ++p;
            } while (i < (unsigned int)(c->last - c->first));
        }
    }
    return result;
}


