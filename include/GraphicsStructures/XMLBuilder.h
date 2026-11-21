#pragma once

namespace GraphicsStructures {
class XMLBuilder {
public:
    virtual ~XMLBuilder();
    virtual void ReadAttributes(const wchar_t** attributes) = 0;
    virtual void Finish() = 0;
    int unk4;
};
}
