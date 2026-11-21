#pragma once

namespace TwoDimArrayCache {
class Entry {
public:
    virtual ~Entry();
    virtual void _purecall() = 0;
    unsigned int key;
    unsigned int referenceCount;
};
}
