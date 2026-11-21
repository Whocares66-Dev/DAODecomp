#pragma once

namespace GraphicsStructures {
class IObjectNodeFunctor {
public:
    virtual ~IObjectNodeFunctor();
    virtual bool operator()(void* node) = 0;
};
class PhysicsNodeFunctor : public IObjectNodeFunctor {
public:
    virtual bool operator()(void* node);
};
}
