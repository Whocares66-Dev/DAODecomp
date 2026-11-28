#define protected public
#include <vector>
#undef protected
template <> __declspec(noinline) void std::vector<void *>::_Tidy();
class AbilityTreeNode
{
  public:
    std::vector<std::vector<void *> *> children;
    void FreeChildren(char keepBuffer);
};
// FUNCTION: 0x0062CDF0
void AbilityTreeNode::FreeChildren(char keepBuffer)
{
    unsigned int count = (unsigned int)children.size();
    for (unsigned int i = 0; i < count; ++i)
    {
        std::vector<void *> *v = (std::vector<void *> *)children[i];
        if (v != 0)
        {
            v->_Tidy();
            operator delete(v);
        }
    }
    if (keepBuffer != 0)
    {
        children.clear();
        std::vector<std::vector<void *> *>().swap(children);
    }
    else
    {
        children.resize(0, 0);
    }
}
