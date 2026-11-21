#pragma once

namespace GraphicsStructures {
class IObjectNodeFunctor {
public:
    virtual ~IObjectNodeFunctor();  // slot 0, 0x00542CC0
    virtual /*?*/ void _purecall(/* signature not read: see the disassembly */) = 0;  /* new slot 1, not yet matched, pure */
};
}
