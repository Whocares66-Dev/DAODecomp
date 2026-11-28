namespace std
{
template <class T> class vector
{
  public:
    int unk0;
    T *first;
    T *last;
    void *begin();
    unsigned size() const
    {
        return first == 0 ? 0 : last - first;
    }
};
} // namespace std

namespace GraphicsStructures
{

extern unsigned short s_frameStamp;

struct BonePaletteEntry
{
    int m[12];
};

class ObjectNodeMeshBlueprint
{
  public:
    int pad0[0x1c0 / 4];
    std::vector<int> unk1c0;
};
class Object
{
  public:
    int pad0[0x80 / 4];
    std::vector<char *> unk80;
};
class ObjectNodeMesh
{
  public:
    char pad0[0x154];
    Object *owner154;
    unsigned instanceCount;
    char pad1[0x174 - 0x15c];
    ObjectNodeMeshBlueprint *field174;
    char pad2[0x1b0 - 0x178];
    BonePaletteEntry *ptr1B0;
    char pad3[2];
    unsigned short s1b6;
    void UpdateBonePalette();
};

// FUNCTION: 0x0055B180
void ObjectNodeMesh::UpdateBonePalette()
{
    ObjectNodeMesh *self = (ObjectNodeMesh *)((char *)this - 0x180);
    if (self->instanceCount > 0)
    {
        unsigned stamp = s_frameStamp;
        if (self->s1b6 != (unsigned short)stamp)
        {
            std::vector<int> *v1 = &self->field174->unk1c0;
            unsigned count1 = v1->size();
            int *bones = (int *)v1->begin();
            BonePaletteEntry *dst = self->ptr1B0;
            std::vector<char *> *v2 = &self->owner154->unk80;
            char **nodes = (char **)v2->begin();
            unsigned count2 = v2->size();
            int root = count1 ? bones[0] : 0;
            for (unsigned i = 0; i < count1; ++i)
            {
                char *node;
                if ((unsigned)bones[i] >= count2)
                {
                    node = nodes[0];
                }
                else
                {
                    node = nodes[bones[i]];
                }
                if (node == 0)
                {
                    node = nodes[root];
                }
                if (node != 0)
                {
                    BonePaletteEntry &out = *dst;
                    const BonePaletteEntry &in = *(BonePaletteEntry *)(node + 0x1c0);
                    out = in;
                }
                ++dst;
            }
            self->s1b6 = (unsigned short)stamp;
        }
    }
}

} // namespace GraphicsStructures
