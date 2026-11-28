#include <vector>
#include "GUI/ScaleformTokenObserver.h"

#include <stddef.h>
namespace
{
typedef GUI::ScaleformTokenObserver StdLayoutClass0;
typedef char StdOffset0_movie[offsetof(StdLayoutClass0, movie) == 0x60 ? 1 : -1];
typedef char StdOffset0_label[offsetof(StdLayoutClass0, label) == 0x64 ? 1 : -1];
typedef char StdOffset0_other80[offsetof(StdLayoutClass0, other80) == 0x80 ? 1 : -1];
typedef char StdOffset0_id[offsetof(StdLayoutClass0, id) == 0x9C ? 1 : -1];
} // namespace

// From src/GUI/0x00524A80_GUI_ScaleformTokenObserver_ScaleformTokenObserver.cpp
// FUNCTION: 0x00524A80
GUI::ScaleformTokenObserver::ScaleformTokenObserver(GuiMovie *movieArg, ECBase::ECString *labelArg, unsigned int idArg,
                                                    ECBase::ECString *tokenPath, ECBase::ECString *extra, float delay)
    : SmartData::TokenStringReplacer(tokenPath, delay), movie(movieArg), label(*extra), other80(*labelArg), id(idArg)
{
}

// From src/GUI/0x00524B10_GUI_ScaleformTokenObserver_ScaleformTokenObserver.cpp
// FUNCTION: 0x00524B10
GUI::ScaleformTokenObserver::~ScaleformTokenObserver()
{
}

// From src/GUI/0x00524B80_GUI_ScaleformTokenObserver_Rebind.cpp
// FUNCTION: 0x00524B80
void GUI::ScaleformTokenObserver::Rebind(const ECBase::ECString &label)
{
    SmartData::TokenStringObserver::Refresh();
    this->label = label;
}

// From src/GUI/0x00524BA0_GUI_ScaleformTokenObserver_OnTokenChanged.cpp
// FUNCTION: 0x00524BA0
void GUI::ScaleformTokenObserver::OnTokenChanged(void *value)
{
    GuiMovie *m = this->movie;
    if (m != 0)
    {
        m->QueueTokenValue(this->id, (ECBase::ECString *)value);
    }
}
