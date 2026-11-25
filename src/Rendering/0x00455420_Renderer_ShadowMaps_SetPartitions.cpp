namespace Renderer {

namespace ShadowMaps {
class __declspec(align(16)) Partition {
    public:
        Partition();
        ~Partition();
        void SetUmbraCameraParameters(void* settings, void* desc);

    private:
        int pad0[0x6d0 / 4];
    };
struct PartitionDescription {
        int a;
        int b;
        int c;
    };
void SetPartitions(PartitionDescription* descs, unsigned int count);
void CreateTargets();
extern Partition* s_partitions;
extern int s_partitionCount;
extern int s_activePartitionCount;
extern PartitionDescription* s_partitionDescriptions;
extern float s_unusedArgument;
}

}

// FUNCTION: 0x00455420
void Renderer::ShadowMaps::SetPartitions(PartitionDescription* descs, unsigned int count)
{
    if (s_partitions != 0) {
        delete[] s_partitions;
        delete[] s_partitionDescriptions;
    }
    s_partitions = new Partition[count];
    s_partitionCount = count;
    s_activePartitionCount = count;
    s_partitionDescriptions = new PartitionDescription[count];
    unsigned int i = 0;
    if (0 < (unsigned int)s_partitionCount) {
        int partOff = 0;
        do {
            s_partitionDescriptions[i] = descs[i];
            ((Partition*)((char*)s_partitions + partOff))->SetUmbraCameraParameters(
                &s_unusedArgument, &s_partitionDescriptions[i]);
            ++i;
            partOff += 0x6d0;
        } while (i < (unsigned int)s_partitionCount);
    }
    CreateTargets();
}
