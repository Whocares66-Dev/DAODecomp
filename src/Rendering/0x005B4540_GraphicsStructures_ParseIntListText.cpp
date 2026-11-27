#include "WideStringStream.h"

// The text readers are __thiscall members of the stream-reading object
// (library: GraphicsStructures::*); this unit keeps its own declaration of that
// class until it has a header.
class GraphicsStructures {
public:
  void ReadIntListFromStream(WideStringStream *stream, void *intVector);
  void ParseIntListText(const ECBase::ECString &text, void *intVector);
};

// FUNCTION: 0x005B4540
void GraphicsStructures::ParseIntListText(const ECBase::ECString &text,
                                          void *intVector) {
  WideStringStream ss;
  ss.ResetWideStringStream(text);
  this->ReadIntListFromStream(&ss, intVector);
}
