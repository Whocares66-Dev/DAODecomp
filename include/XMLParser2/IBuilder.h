#pragma once

namespace XMLParser2 {
class IBuilder {
public:
    virtual ~IBuilder();
    virtual void StartElement(unsigned short* name, unsigned short** attrs) = 0;
    virtual void EndElement(unsigned short* name) = 0;
    virtual void CharacterData(const wchar_t* text, int count) = 0;
};
}
