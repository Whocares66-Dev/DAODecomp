#pragma once
namespace Graphics { class Texture; }
#pragma push_macro("ResourceHandle")
#undef ResourceHandle
#include "ResourceHandle.h"
#include <map>

#include "Multithreading/SynchSafePointer.h"

struct TextureParameterMapResourceHandle
{
    Multithreading::SynchSafePointer<Graphics::Texture> ptr;
    TextureParameterMapResourceHandle() : ptr(0)
    {
    }
};
#pragma pop_macro("ResourceHandle")
#ifdef ResourceHandle
// Older includers give the map's owning handle a translation-unit-local name.
typedef TextureParameterMapResourceHandle ResourceHandle;
#endif

struct TreeNode
{
    TreeNode *left;
    TreeNode *parent;
    TreeNode *right;
    char pad[0x0d];
    char isNil;
};
struct TreeIter
{
    void *tree;
    void *node;
    TreeIter(void *t, void *n) : tree(t), node(n)
    {
    }
};
namespace Graphics
{
class TextureParameterMap : public std::map<unsigned int, Multithreading::SynchSafePointer<Graphics::Texture> >
{
  public:
    TextureParameterMap(Multithreading::SynchSafePointer<Graphics::Texture> handle_object);
    ~TextureParameterMap();
    TextureParameterMap &operator=(const TextureParameterMap &other); // 0x005027B0
    unsigned int defaultKey;
    TextureParameterMapResourceHandle defaultValue;
};
} // namespace Graphics
