// best attempt, score 4 (0 = match), Claude Haiku 5.5: score 4: 0 bytes differ, all 107 bytes match. Only remaining complaint is a NAME conflict: the base dtor call at +0x55 goes to 0x00419020, which the library names ??1GRefCountBaseImpl@@UAE@XZ, while the library also labels 0x00510820 as GRefCountBaseImpl::~GRefCountBaseImpl. Our declared virtual ~GRefCountBaseImpl() cannot take the mangled name truthfully. NAME: 0x00419020 vs 0x00510820 both labelled as the GRefCountBaseImpl dtor; library should separate them (one is likely the thunk/a different class's dtor). Layout: vptr at 0, int pad0[3], ECBase::ECString name at 0x10, pad1[2], Resources GFile_data at 0x2C, unk30, unk34; body = GFile_data.Release().
#include "Resources.h"  // verified class header (tools/adopt.py)
// This caller retains the legacy potentially-throwing base cleanup.
#define throw(...)
#include "GRefCountBaseImpl.h"  // verified class header (tools/adopt.py)
#undef throw

inline Resources::~Resources() { Release(); }

namespace GUI {
class ScaleformResourceFile : public GRefCountBaseImpl {
public:
    ECBase::ECString name;
    Resources GFile_data;
    int unk30;
    int unk34;
    virtual ~ScaleformResourceFile();
};
}

// FUNCTION: 0x00522F50
GUI::ScaleformResourceFile::~ScaleformResourceFile() {
}
