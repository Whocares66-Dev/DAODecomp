#include "WideStringStream.h"

// The text readers are __thiscall members of the stream-reading object
// (library: GraphicsStructures::*); this unit keeps its own declaration of that
// class until it has a header.
class GraphicsStructures {
public:
  void ReadFloatListFromStream(WideStringStream *stream, void *floatVector);
  void ParseFloatListText(const ECBase::ECString &text, void *floatVector);
};

// FUNCTION: 0x005B4680
void GraphicsStructures::ParseFloatListText(const ECBase::ECString &text,
                                            void *floatVector) {
  WideStringStream ss;
  ss.ResetWideStringStream(text);
  this->ReadFloatListFromStream(&ss, floatVector);
}
