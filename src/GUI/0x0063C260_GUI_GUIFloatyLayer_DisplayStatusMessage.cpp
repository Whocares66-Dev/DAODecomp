class GuiMovie;

namespace GUI {

class ScaleformManager {
public:
    GuiMovie* FindMovie(void* name);
};

class GUIFloatyLayer {
public:
    void DisplayStatusMessage(void* text, unsigned int colour);
};

}

class GuiMovie {
public:
    void Invoke(const char* method, void* a, void* b, int c);
};

extern GUI::ScaleformManager* g_scaleformManager;
extern char g_floatyLayerMovieName[0x1c];

// FUNCTION: 0x0063C260
void GUI::GUIFloatyLayer::DisplayStatusMessage(void* text, unsigned int colour)
{
    GuiMovie* movie = g_scaleformManager->FindMovie(&g_floatyLayerMovieName);
    if (movie != 0) {
        int s[12];
        s[0] = 0;
        void* p;
        if (*(unsigned int*)((char*)text + 0x18) >= 8) {
            p = *(void**)((char*)text + 4);
        } else {
            p = (char*)text + 4;
        }
        double d = (double)colour;
        s[4] = 5;
        s[6] = (int)p;
        s[8] = 3;
        *(double*)&s[10] = d;
        movie->Invoke("FloatyLayer.DisplayStatusMessage", s, s + 4, 2);
    }
}
