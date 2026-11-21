#pragma once

namespace GraphicsStructures {
class IObjectNodeMesh {
public:
    virtual ~IObjectNodeMesh();
    virtual void unk04() = 0;
    virtual void unk08() = 0;
    virtual void unk0C() = 0;
    virtual void unk10() = 0;
    virtual void unk14() = 0;
    virtual bool SetColor(void* value) = 0;
    virtual void unk1C() = 0;
    virtual void unk20() = 0;
};
}

