inline void *operator new(unsigned int, void *p)
{
    return p;
}
inline void operator delete(void *, void *)
{
}

namespace GraphicsStructures
{
class ObjectNodeTerrain
{
  public:
    ObjectNodeTerrain(void *owner, void *blueprint);
};
} // namespace GraphicsStructures

// FUNCTION: 0x005B2B30
void *__cdecl GraphicsStructures_ObjectNodeTerrain_ObjectNodeTerrain(void *memory, void *owner, void *blueprint)
{
    return new (memory) GraphicsStructures::ObjectNodeTerrain(owner, blueprint);
}
