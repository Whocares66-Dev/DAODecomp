void __stdcall __ehvec_dtor(void* ptr, unsigned int size, int count, void (__thiscall *dtor)(void*));
void __cdecl operator_delete(void* p);

class FrameBufferEffect {
public:
    virtual ~FrameBufferEffect();
};

namespace Renderer {
namespace ShadowMaps {

void __cdecl ReleaseCommander();

class __declspec(align(16)) Partition {
public:
    ~Partition();
    int pad0[0x6d0 / 4];
};

extern int s_flags;
extern int s_partitionCount;
extern int s_activePartitionCount;
extern FrameBufferEffect* s_effect;
extern Partition* s_partitions;
extern void* s_partitionDescriptions;
extern void* s_temporaryTarget;

// FUNCTION: 0x00453AB0
void __cdecl Shutdown()
{
    if (s_flags & 1) {
        if (s_partitions != 0) {
            delete[] s_partitions;
        }
        s_partitions = 0;
        if (s_effect != 0) {
            delete s_effect;
        }
        s_effect = 0;
        s_temporaryTarget = 0;
        operator_delete(s_partitionDescriptions);
        s_partitionDescriptions = 0;
        ReleaseCommander();
        s_flags = s_flags & 0xfffffffe;
        s_partitionCount = 0;
        s_activePartitionCount = 0;
    }
}

}
}
