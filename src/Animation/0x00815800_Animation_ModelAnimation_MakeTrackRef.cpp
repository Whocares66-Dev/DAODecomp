#include "Gff4/StructReader.h"

struct TrackRef {
	void* vf;
	void* vb;
	unsigned raw;
	unsigned typeWord;
};

namespace Animation {
class ModelAnimation {
public:
	void Load();
	void* MakeTrackRef(void* out, void* arg);
	int pad0[2];
	float clipLength;
};
}

// FUNCTION: 0x00815800
void* Animation::ModelAnimation::MakeTrackRef(void* out, void* arg)
{
	TrackRef* o = (TrackRef*)out;
	if (arg != 0) {
		Gff4::StructReader* reader = (Gff4::StructReader*)this;
		unsigned tmp;
		unsigned typeWord = *(unsigned short*)reader->GetFieldTypeWord(&tmp, (Gff4::Field*)arg);
		unsigned raw = reader->GetFieldRawDword((Gff4::Field*)arg);
		o->vf = ((void**)this)[0];
		o->typeWord = typeWord;
		o->vb = ((void**)this)[1];
		o->raw = raw;
		return out;
	}
	o->vf = 0;
	o->vb = 0;
	o->typeWord = 0xffffffff;
	o->raw = 0xffffffff;
	return out;
}
