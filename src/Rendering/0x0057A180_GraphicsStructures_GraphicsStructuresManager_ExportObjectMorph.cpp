#include "Multithreading/SynchSafePointer.h"
// Candidate for 0x0057A180
// GraphicsStructures::GraphicsStructuresManager::ExportObjectMorph

namespace Multithreading
{
}

namespace std
{
class wstring
{
  public:
    void operator=(void *other);
};
} // namespace std

namespace Stub
{
struct Folded
{
    void *GetDword_0x0();
};
} // namespace Stub

namespace GraphicsStructures
{
class Morph
{
  public:
    unsigned char Write(unsigned int platformTag, void **outData, unsigned int *outSize);
};

class GraphicsStructuresManager
{
  public:
    unsigned char ExportObjectMorph(void *object8, void *name, int a, int b, int c);
};
} // namespace GraphicsStructures

namespace Graphics
{
class IMorphObject
{
  public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2C();
    virtual void vf30();
    virtual void vf34();
    virtual void vf38();
    virtual void vf3C();
    virtual void vf40();
    virtual void vf44();
    virtual void vf48();
    virtual void vf4C();
    virtual void vf50();
    virtual void vf54();
    virtual void vf58();
    virtual void vf5C();
    virtual void vf60();
    virtual void vf64();
    virtual void vf68();
    virtual void vf6C();
    virtual void vf70();
    virtual void vf74();
    virtual void vf78();
    virtual void vf7C();
    virtual void vf80();
    virtual void vf84();
    virtual void vf88();
    virtual void vf8C();
    virtual void vf90();
    virtual void vf94();
    virtual void vf98();
    virtual void vf9C();
    virtual void vfA0();
    virtual void vfA4();
    virtual void vfA8();
    virtual void vfAC();
    virtual void vfB0();
    virtual void vfB4();
    virtual void vfB8();
    virtual void vfBC();
    virtual void vfC0();
    virtual void vfC4();
    virtual void vfC8();
    virtual void vfCC();
    virtual void vfD0();
    virtual void vfD4();
    virtual void vfD8();
    virtual void vfDC();
    virtual void *vfE0();
    virtual void *vfE4();
};
} // namespace Graphics

// FUNCTION: 0x0057A180
unsigned char GraphicsStructures::GraphicsStructuresManager::ExportObjectMorph(void *object8, void *name, int a, int b,
                                                                               int c)
{
    if (object8 != 0)
    {
        Graphics::IMorphObject *o = (Graphics::IMorphObject *)((char *)object8 - 8);
        void *other = o->vfE4();
        Multithreading::SynchSafePointer<void> sp(other);
        if (sp.target == 0)
        {
        }
        else
        {
            if (*(int *)((char *)name + 0x14) != 0)
            {
                Stub::Folded *s = (Stub::Folded *)&sp;
                void *dst = s->GetDword_0x0();
                ((std::wstring *)((char *)dst + 8))->operator=(name);
            }
            unsigned char r = ((GraphicsStructures::Morph *)((Stub::Folded *)&sp)->GetDword_0x0())
                                  ->Write(a, (void **)b, (unsigned int *)c);
            return r;
        }
    }
    return 0;
}
