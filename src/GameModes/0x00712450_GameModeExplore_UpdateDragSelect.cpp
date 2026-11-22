#include <stdlib.h>
struct Point { int x,y; Point() {} Point(int a,int b):x(a),y(b) {} };
namespace ECBase { template<class T> struct ECDynArray { int unk0; T *first, *last, *end; __forceinline unsigned size() const { return first == 0 ? 0 : (unsigned)(((int)last-(int)first)>>2); } }; }
typedef ECBase::ECDynArray<unsigned int> Selection;
#include <GraphicsStructures/SelectionBox.h>
class IGUISystem { public:
#define V(n) virtual void vf##n();
V(0) V(1) V(2) V(3) V(4) V(5) V(6) V(7) V(8) V(9) V(10) V(11) V(12) V(13) V(14) V(15) V(16) V(17) V(18) V(19) V(20) V(21) V(22) V(23) V(24) V(25) V(26) V(27) V(28) V(29) V(30) V(31) V(32) V(33) V(34) V(35) V(36) V(37) V(38) V(39) V(40) V(41) V(42) V(43) V(44) V(45) V(46) V(47) V(48) V(49) V(50) V(51) V(52) V(53) V(54) V(55) V(56) V(57) V(58) V(59) V(60) V(61) V(62) V(63) V(64) V(65) V(66) V(67) V(68) V(69) V(70) V(71)
virtual GraphicsStructures::SelectionBox* GetSelectionBox(); };
class CameraControllerExplore { public: V(0) V(1) V(2) V(3) V(4) V(5) V(6) V(7) V(8) V(9) V(10) V(11) V(12) V(13) V(14) V(15) virtual bool vf16(); };
class GameModeController { public: int pad[24]; CameraControllerExplore* cameraController; };
class CCParty { public: bool SetSelection(Selection*,bool); };
class CClientExoApp { public: int pad[69]; GameModeController* gameModeController; int pad118[16]; IGUISystem* guiSystem; CCParty* GetParty(); };
extern CClientExoApp* g_clientExoApp;
class Input { public: static Input* Get(); bool IsDown(int*); int* AxisPair(int*,int*); };
class GameModeExplore { public: int pad[23]; int modeNumber; static bool s_dragSelecting, s_dragBoxMoved; static Point s_dragSelectStart; static Selection s_dragSelection; void BeginDragSelect(); void SetDragSelectHighlight(Selection*,bool); void RebuildDragSelection(Selection*); void UpdateDragSelect(); };
// Tracks drag selection and updates the visible selection rectangle.
// FUNCTION: 0x00712450
void GameModeExplore::UpdateDragSelect() {
 GraphicsStructures::SelectionBox* box = g_clientExoApp->guiSystem->GetSelectionBox();
 if (!box) return;
 if (!g_clientExoApp->gameModeController->cameraController->vf16() && modeNumber != 1) { box->visible = false; return; }
 bool down;
 { int key1=0x30; int key2;
 down=Input::Get()->IsDown(&key1) || (key2=0x31, Input::Get()->IsDown(&key2));
 }
 static Point s_noDragStart(-1,-1);

 if (!s_dragSelecting && down) {
     if (s_dragSelectStart.x == s_noDragStart.x && s_dragSelectStart.y == s_noDragStart.y) {
       Point temp; int key=0x2b; int* v=Input::Get()->AxisPair(&temp.x,&key); s_dragSelectStart.x=v[0]; s_dragSelectStart.y=v[1];
     } else {
       Point temp; int key=0x2b; int* v=Input::Get()->AxisPair(&temp.x,&key);
       if (abs(v[0]-s_dragSelectStart.x)*2 > 7) BeginDragSelect();
     }
 } else if (s_dragSelecting) {
 if (down) {
   SetDragSelectHighlight(&s_dragSelection,false); RebuildDragSelection(&s_dragSelection); SetDragSelectHighlight(&s_dragSelection,true);
 } else {
   SetDragSelectHighlight(&s_dragSelection,false);
   CCParty* party=g_clientExoApp->GetParty();
   if (party && s_dragSelection.size()) party->SetSelection(&s_dragSelection,true);
   s_dragSelecting=false; s_dragSelectStart=s_noDragStart; box->visible=false; return;
 }
 } else {
 SetDragSelectHighlight(&s_dragSelection,false); s_dragSelectStart=s_noDragStart;
 }
 if (s_dragSelecting) {
   Point p; box->visible=true; int key=0x2b; Input::Get()->AxisPair(&p.x,&key);
   Point tl(p.x<s_dragSelectStart.x?p.x:s_dragSelectStart.x,
            p.y<s_dragSelectStart.y?p.y:s_dragSelectStart.y);
   Point br(p.x>s_dragSelectStart.x?p.x:s_dragSelectStart.x,
            p.y>s_dragSelectStart.y?p.y:s_dragSelectStart.y);
   if (!s_dragBoxMoved && (abs(tl.x-br.x)>2 || abs(tl.y-br.y)>2)) s_dragBoxMoved=true;
   box->SetCorners(&tl.x,&br.x);
 } else box->visible=false;
}
