#pragma once

#include <vector>

namespace Renderer
{
class SQObject
{
  public:
    int pad[3];
    unsigned version;
    std::vector<void *> classes;
    void GetClasses(unsigned int *count, void ***data);
};
} // namespace Renderer
