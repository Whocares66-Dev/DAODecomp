void *operator new[](unsigned int size);
struct Vtx
{
    float position[3];
    float u, v, u2, v2;
    unsigned color;
};

#include "GraphicsStructures/VertexPool.h"

namespace std
{
struct _TreeNode
{
    _TreeNode *left;
    _TreeNode *parent;
    _TreeNode *right;
    unsigned key;
    void *value;
    unsigned char color;
    unsigned char isNil;
};
template <class T> struct _Tree
{
    _TreeNode *_Buynode();
};
template <class K, class V> struct map : _Tree<int>
{
    int unk0;
    _TreeNode *head;
    int size;
    int unkC;
    int unk10;
    map()
    {
        head = _Buynode();
        head->isNil = 1;
        head->parent = head;
        head->left = head;
        head->right = head;
        size = 0;
        unk10 = 0;
    }
    ~map();
};
} // namespace std

namespace D3DDriver
{
class D3DGraphicsDevice
{
  public:
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual int CreateVB(void *d, unsigned size, int a, int b, int c, int e);
    virtual int CreateIB(void *d, unsigned size, int a, int b);
};
class D3DGraphicsDriverManager
{
  public:
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual D3DGraphicsDevice *GetDevice();
    static D3DGraphicsDriverManager *Get();
};
} // namespace D3DDriver

namespace GraphicsStructures
{
class SplatObjectVertexPool : public VertexPool
{
  public:
    SplatObjectVertexPool(unsigned int columns, unsigned int rows, unsigned int slots);
    virtual ~SplatObjectVertexPool();
    virtual void Lock();
    virtual bool Unlock();
    unsigned int unk34;
    unsigned int unk38;
    unsigned int unk3C;
    unsigned int unk40;
    unsigned int unk44;
    unsigned int unk48;
    std::map<unsigned int, void *> unk4C;
    int unk60;
    Vtx *unk64;
};
} // namespace GraphicsStructures

__forceinline unsigned short GridIndex(unsigned row, unsigned column, unsigned rowOffset, unsigned columnOffset)
{
    return (unsigned short)row + rowOffset + (unsigned short)column + columnOffset;
}

// FUNCTION: 0x00562760
GraphicsStructures::SplatObjectVertexPool::SplatObjectVertexPool(unsigned int columns, unsigned int rows,
                                                                 unsigned int slots)
{
    unsigned capacity = (const volatile unsigned &)slots;
    unk3C = capacity;

    unk2C = 0x20;
    D3DDriver::D3DGraphicsDevice *dev = D3DDriver::D3DGraphicsDriverManager::Get()->GetDevice();
    unk34 = columns * rows;
    unk38 = (rows - 1) * (columns - 1) * 6;
    unk30 = 0;
    unsigned int indexCapacity = unk38 * capacity * 2;
    unsigned short *indices = new unsigned short[indexCapacity];
    unsigned short *p = indices;
    for (unsigned s = 0; s < slots; s++)
    {
        unsigned base = unk34 * s;
        for (unsigned y = 0; y < rows - 1; y++)
        {
            for (unsigned x = 0; x < columns - 1; x++)
            {
                if ((x ^ y) & 1)
                {
                    p[0] = GridIndex(base, x, 0, 0);
                    p[1] = GridIndex(base, x, columns, 1);
                    p[2] = GridIndex(base, x, 0, 1);
                    p[3] = GridIndex(base, x, 0, 0);
                    p[4] = GridIndex(base, x, columns, 0);
                    p[5] = GridIndex(base, x, columns, 1);
                }
                else
                {
                    p[0] = GridIndex(base, x, 0, 0);
                    p[1] = GridIndex(base, x, columns, 0);
                    p[2] = GridIndex(base, x, 0, 1);
                    p[3] = GridIndex(base, x, 0, 1);
                    p[4] = GridIndex(base, x, columns, 0);
                    p[5] = GridIndex(base, x, columns, 1);
                }
                p += 6;
            }
            base += rows;
        }
    }
    unsigned total = unk34 * slots;
    unk64 = new Vtx[total];
    Vtx *v = unk64;
    for (unsigned s = 0; s < slots; ++s)
    {
        for (unsigned y = 0; y < rows; y++)
        {
            float rowTexCoord = (float)y / (float)(rows - 1);
            for (unsigned x = 0; x < columns; x++)
            {
                v->u = (float)x / (float)(columns - 1);
                v->v = rowTexCoord;
                v->u2 = 0;
                v->v2 = 0;
                v->color = -1;
                ++v;
            }
        }
    }
    unk24 = dev->CreateVB(unk64, unk2C * total, 3, 1, 0, 0);
    unk28 = dev->CreateIB(indices, unk38 * slots * 2, 2, 0);
    unk40 = 0;
    unk44 = 0;
    unk48 = 0;
    unk60 = 0;
    ::operator delete(indices);
}
