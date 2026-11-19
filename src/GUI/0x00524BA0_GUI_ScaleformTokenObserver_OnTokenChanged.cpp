// Candidate for 0x00524BA0 GUI::ScaleformTokenObserver::OnTokenChanged.

class GuiMovie {
public:
    void QueueTokenValue(unsigned int id, void* value);
};

namespace GUI {
class ScaleformTokenObserver {
public:
    char pad0[0x60];
    GuiMovie* movie;
    char pad64[0x38];
    unsigned int id;
    void OnTokenChanged(void* value);
};
}

// FUNCTION: 0x00524BA0
void GUI::ScaleformTokenObserver::OnTokenChanged(void* value)
{
    GuiMovie* m = this->movie;
    if (m != 0) {
        m->QueueTokenValue(this->id, value);
    }
}
