namespace Renderer {
namespace ShadowMaps {

class Partition {
public:
    void Reset();
};

extern Partition* s_partitions;
extern int s_partitionCount;

// FUNCTION: 0x00452910
void __cdecl ResetPartitions()
{
    if (s_partitions != 0) {
        unsigned i = 0;
        if (i < (unsigned)s_partitionCount) {
            do {
                Partition* p = (Partition*)((char*)s_partitions + i * 0x6d0);
                p->Reset();
                ++i;
            } while (i < (unsigned)s_partitionCount);
        }
    }
}

}
}
