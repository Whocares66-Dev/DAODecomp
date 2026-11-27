#pragma once
#include <hash_map>
#include "ECBase/ECString.h"
#include "ECBase/ECStringHashParams.h"
#include "XMLParser3000/XMLNodeBuilder.h"

template <>
ECBase::ECString &stdext::hash_map<ECBase::ECString, ECBase::ECString,
                                   ECBase::ECHashParams<ECBase::ECString> >::
operator[](const ECBase::ECString &key);

namespace GraphicsStructures {
class MorphPartXMLBuilder : public XMLParser3000::XMLNodeBuilder {
public:
  typedef stdext::hash_map<ECBase::ECString, ECBase::ECString,
                           ECBase::ECHashParams<ECBase::ECString> >
      AttributeMap;
  virtual ~MorphPartXMLBuilder(); // slot 0, 0x00587E10
  virtual void ReadAttributes(void *attributeMap) {
    ReadAttributes(static_cast<AttributeMap *>(attributeMap));
  }
  void ReadAttributes(AttributeMap *attributeMap); // 0x00589C70
  MorphPartXMLBuilder();                           // 0x00587D50
  ECBase::ECString morphName;                      // +0x10
};
} // namespace GraphicsStructures
