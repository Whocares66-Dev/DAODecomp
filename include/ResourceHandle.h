#pragma once

class ResourceHandle {
public:
    void* target;
    bool weak;
    ResourceHandle& operator=(const ResourceHandle& other);
};
