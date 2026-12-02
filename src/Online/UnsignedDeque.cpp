#include "DADM.h"
#include "DADM/PacketBuffer.h"
#include "OnlineFeatures.h"
#include "StartDADMServiceTask.h"
#include "Multithreading/ThreadManager.h"
#include "EclipseGame.h"
#include "CClientExoApp.h"
#include "VC8VectorAccess.h"
#include "HttpManager.h"
#include "OfferManager.h"
#include "Offer.h"
#include "ContentManager.h"
#include "AddInsManager.h"
#include "PRCDownloadingContent.h"
#include "ECResMan/ResMan.h"
#include "EngineServices.h"
#include "ECLog.h"
#include "Online/HttpRequest.h"
#include "GameModeController.h"
#include <windows.h>
#include <shlobj.h>
#include <stdlib.h>
#include <string.h>
#include "dao_vc8_intrin.h"
#include "Stub.h"
#include <string>
#include <vector>
#include "ECBase/ECString.h"
#include "PopupData.h"
#include "GUI/DragonAgeGUISystem.h"
#pragma intrinsic(_ReadWriteBarrier)

// The standard-library members DADM.cpp calls out of line (declared there without a body).

// FUNCTION: 0x0048E6D0 std::deque<unsigned int>::deque
template __declspec(noinline) std::deque<unsigned int>::deque(const std::deque<unsigned int> &);
