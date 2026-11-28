
#include "GraphicsStructures/Object.h"
namespace std
{
struct _Tree
{
    void *_Buynode();
};
} // namespace std

namespace GraphicsStructures
{

class CrustHookMap
{
  public:
    CrustHookMap()
    {
        head = ((std::_Tree *)this)->_Buynode();
        *((unsigned char *)head + 0x15) = 1;
        ((void **)head)[1] = head;
        ((void **)head)[0] = head;
        ((void **)head)[2] = head;
        size = 0;
        defaultValue = 0;
        followedObject = 0;
    }
    void AddNode(void *node);
    int unk0;
    void *head;
    int size;
    int unkC;
    void *defaultValue;
    void *followedObject;
};

} // namespace GraphicsStructures

// FUNCTION: 0x0054EA50
void GraphicsStructures::Object::AddCrustNode(void *crustNode)
{
    if (crustMap == 0)
    {
        crustMap = new CrustHookMap;
    }
    crustMap->AddNode(crustNode);
}
