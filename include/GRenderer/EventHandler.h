#pragma once

class GRenderer {
public:
class EventHandler {
public:
    virtual ~EventHandler() {}
    // The default event callback is the folded no-op that returns with ret 8.
    virtual void vf04(GRenderer* renderer, int event) {}
    EventHandler* DeletingDestructor(unsigned char flags);
};
};

