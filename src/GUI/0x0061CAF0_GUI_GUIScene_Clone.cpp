#include "SmartData/SmartObject.h"
#include "ECBase/ECString.h"
#include <vector>
#include <string>
#include <list>
// Candidate for 0x0061CAF0 GUI::GUIScene::Clone.




#include "GUI/GUIScene.h"
namespace GUI {

}

// FUNCTION: 0x0061CAF0
SmartData::SmartObject* GUI::GUIScene::Clone()
{
    return new GUIScene(*this);
}
