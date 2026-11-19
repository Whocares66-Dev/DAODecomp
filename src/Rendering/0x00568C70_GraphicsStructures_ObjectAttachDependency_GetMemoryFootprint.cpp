namespace GraphicsStructures {
class ObjectAttachDependency {
public:
    void GetMemoryFootprint(unsigned int* total, unsigned int* other);
};
}

// FUNCTION: 0x00568C70
void GraphicsStructures::ObjectAttachDependency::GetMemoryFootprint(unsigned int* total, unsigned int* other)
{
    *total = 0;
    *other = 0;
    *total += 0x50;
}
