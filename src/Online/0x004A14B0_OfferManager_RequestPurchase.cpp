#include "OfferManager.h"
#include "EclipseGame.h"
#include "OnlineFeatures.h"
#include "Online/HttpRequest.h"
#include "HttpManager.h"
#include "Stub.h"
#include "EngineServices.h"
#include "ECLog.h"

// FUNCTION: 0x004A14B0
bool OfferManager::RequestPurchase(ECBase::ECDynArray<int> ids)
{
    if (!EclipseGame::Get() || ids.InlineSize() == 0 || !EclipseGame::Get()->GetOnlineFeatures()->unkDE)
        return false;

    HttpManager* manager = EclipseGame::Get()->GetOnlineFeatures()->httpManager;
    Online::HttpRequest request(0x16, true);
    ECBase::ECString products;
    for (unsigned i = 0; i < ids.InlineSize(); ++i) {
        if (EclipseGame::Get()) {
            ECBase::ECString id(static_cast<long>(ids[i]), 0);
            EclipseGame::Get()->GetOnlineFeatures()->SendOnlineTelemetry(
                0x47414D45, 0x504F5043, &id, 0);
        }
        if (i != 0)
            products.append(1, L',');
        ECBase::ECString::Format(&products, L"%s%s%d", products.c_str(), L"OFB-DRGN:", ids[i]);
    }
    request.parameters[L"products"] = products;
    if (manager) {
        manager->QueueRequest(&request);
        if (!Stub::ReturnFalse() && EngineServices::Get()) {
            ECLog::Log(static_cast<ECLog*>(EngineServices::GetLog()), L".\\OfferManager.cpp", 0x615,
                       0x2e, L"Purchase request: %s.", products.c_str());
        }
        ECBase::ECString::Format(&products, L"products=%s", products.c_str());
        return true;
    }
    return false;
}
