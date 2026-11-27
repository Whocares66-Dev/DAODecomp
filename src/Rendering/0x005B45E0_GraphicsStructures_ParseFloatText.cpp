#include "WideStringStream.h"

// The text readers are __thiscall members of the stream-reading object
// (library: GraphicsStructures::*); this unit keeps its own declaration of that
// class until it has a header.
class GraphicsStructures {
public:
  void ReadFloatFromStream(WideStringStream *stream, float *out);
  void ParseFloatText(const ECBase::ECString &text, float *out);
};

// FUNCTION: 0x005B45E0
void GraphicsStructures::ParseFloatText(const ECBase::ECString &text,
                                        float *out) {
  WideStringStream ss;
  ss.ResetWideStringStream(text);
  this->ReadFloatFromStream(&ss, out);
}
