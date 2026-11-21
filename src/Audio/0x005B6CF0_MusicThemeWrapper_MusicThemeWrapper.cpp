#include "EclipsePrivate/CMusicThemeContent.h"  // verified class header (tools/adopt.py)
namespace EclipsePrivate {

}

class MusicThemeWrapper {
public:
    EclipsePrivate::CMusicThemeContent* content;

    // FUNCTION: 0x005B6CF0
    ~MusicThemeWrapper();
};

MusicThemeWrapper::~MusicThemeWrapper() {
    if (content != 0) {
        delete content;
        content = 0;
    }
}
