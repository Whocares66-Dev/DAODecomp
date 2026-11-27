#include "WideStringStream.h"

// The text readers are __thiscall members of the stream-reading object
// (library: GraphicsStructures::*); this unit keeps its own declaration of that
// class until it has a header.
class GraphicsStructures {
public:
  void ReadFloatsFromStream(WideStringStream *stream, float *out, int count);
  void ParseFloatsText(const ECBase::ECString &text, float *out, int count);
};

// FUNCTION: 0x005B47F0
void GraphicsStructures::ParseFloatsText(const ECBase::ECString &text,
                                         float *out, int count) {
  WideStringStream ss;
  ss.ResetWideStringStream(text);
  this->ReadFloatsFromStream(&ss, out, count);
}
