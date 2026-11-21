#pragma once

namespace Graphics {
class IWindWorld {
public:
    virtual ~IWindWorld();
    virtual void SetWind(void* wind) = 0;
    virtual void Update() = 0;
    virtual void CreateWindProxy() = 0;
    virtual void DestroyWindProxy(void* proxy) = 0;
};
}
