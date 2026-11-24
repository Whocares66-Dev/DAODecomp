#include "ECBase/ECString.h"


namespace GUI {
class ScaleformManager {
public:
    void PreloadMovieDef( const ECBase::ECString& name);
};
}

extern GUI::ScaleformManager* g_scaleformManager;

class GuiFSCommand {
public:
    static void LoadMovie(int unused, const char* name);
};

// FUNCTION: 0x0051B720
void GuiFSCommand::LoadMovie(int unused, const char* name)
{
    g_scaleformManager->PreloadMovieDef(name);
}
