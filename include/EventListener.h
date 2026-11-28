#pragma once

#include <vector>

class CResGFF;

class EventListener
{
  public:
    EventListener();
    int ReadFromGff3(CResGFF *resGff, unsigned int *structRef);

    int eventType;
    std::vector<int> objects;
};
