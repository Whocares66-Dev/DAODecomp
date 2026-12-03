#pragma once
#include "NXU/TiXmlAttributeSet.h"
#include "TiXmlParsingData.h"
#include <stdio.h>

// The game's own TinyXML (global namespace, 0x004B50F0..0x004B8800), a second
// copy of the library beside PhysX's NXU one (0x008D5xxx). Only what the engine
// code reading XML uses is declared here; the rest is the TinyXML cluster's.
// The attribute set has NXU's layout and TiXmlAttribute::Next is one folded
// body for both copies (0x008D6090), so the attribute types are NXU's.
class TiXmlElement;
class TiXmlVisitor;

// 0x2C bytes: TiXmlBase (vftable, row, col, userData), then the node's links
// and value.
class TiXmlNode
{
  public:
    virtual ~TiXmlNode();
    virtual void Print(FILE *cfile, int depth) const; // slot 1 (exe library name)
    virtual const char *Parse(const char *text, TiXmlParsingData *prevData,
                              TiXmlEncoding encoding); // slot 2 (exe library name)
    virtual void vf0C();
    virtual void vf10();
    virtual TiXmlElement *vf14(); // slot 5 (0x14): the element cast SaveAddInsXml 0x005FA090 calls on a non-const node
    virtual TiXmlElement *ToElement(); // slot 6 (0 unless the node is an element)

    TiXmlNode *LinkEndChild(TiXmlNode *addThis);         // 0x004B5CD0
    bool RemoveChild(TiXmlNode *removeThis);             // 0x004B5480
    TiXmlNode *FirstChild(const char *value);            // 0x004B54E0
    TiXmlElement *FirstChildElement();                   // 0x004B5580
    TiXmlElement *FirstChildElement(const char *value);  // 0x004B55B0
    TiXmlElement *NextSiblingElement(const char *value); // 0x004B55F0
    const char *Value() const
    {
        return value.data();
    }

    int row;                // +0x04
    int col;                // +0x08
    void *userData;         // +0x0C
    TiXmlNode *parent;      // +0x10
    int type;               // +0x14
    TiXmlNode *firstChild;  // +0x18
    TiXmlNode *lastChild;   // +0x1C
    NXU::TiXmlString value; // +0x20 (the element's tag)
    TiXmlNode *prev;        // +0x24
    TiXmlNode *next;        // +0x28
};

class TiXmlElement : public TiXmlNode
{
  public:
    TiXmlElement(const char *value);                           // 0x004B6D90
    void SetAttribute(const char *name, const char *value);    // 0x004B5DE0
    void SetAttribute(const char *name, int value);            // 0x004B6E90
    const char *GetText() const;                                  // 0x004B5690
    const char *Attribute(const char *name) const;                 // 0x004B5D80
    const char *Attribute(const char *name, int *value) const; // 0x004B5DA0
    __forceinline NXU::TiXmlAttribute *FirstAttribute()
    {
        return attributeSet.First();
    }
    NXU::TiXmlAttributeSet attributeSet; // +0x2C
};
