#include "OnlineFeatures.h"

struct FeslErrorEntry
{
    const char *name;
    int reason;
    const char *GetName() const
    {
        return name;
    }
    int GetReason() const
    {
        return reason;
    }
};

ECBase::ECString OnlineFeatures::GetFeslErrorText(int code, int count, void *entries)
{
    ECBase::ECString result;
    switch (code)
    {
    case 100:
        result = "Authentication failure.";
        break;
    case 197:
        result = "Account action for a 3rd-party service profile is not permitted "
                 "on the EA backend.";
        break;
    case 101:
        result = "Unable to log in to the Dragon Age servers. The username or "
                 "password is incorrect. Please try again.";
        break;
    case 102:
        result = "The account has been disabled.";
        break;
    case 108:
        result = "Account needs parental verification to proceed.";
        break;
    case 103:
        result = "The account  has been banned.";
        break;
    case 105:
        result = "The account is in the pending state.";
        break;
    case 120:
        result = "The user isn't entitled to play this specific game online.";
        break;
    case 121:
        result = "The user has made too many login attempts with an invalid password.";
        break;
    case 122:
        result = "The user supplied an invalid password.";
        break;
    case 123:
        result = "The user hasn't registered this game.";
        break;
    case 250:
        result = "The specified account has been deactivated by user request.";
        break;
    case 251:
        result = "The specified account was merged into a second account.";
        break;
    case -165:
        result = "The user's age is less than the minimum age required to create "
                 "an account.";
        break;
    case 160:
        result = "An EA account record with a conflicting name already exists.";
        break;
    case 161:
        result = "The specified e-mail address has been blocked";
        break;
    case 164:
        result = "The account name has been disabled by customer service.";
        break;
    case 163:
        result = "This master account already has the maximum number of Personas.";
        break;
    case 20:
        result = "The user hasn't been authenticated yet.";
        break;
    case -707:
        result = "You must be connected to the FESL servers to perform this function.";
        break;
    case -709:
        result = "At least one of the specified achievements is not defined on the "
                 "server.";
        break;
    case -702:
        result = "An error occurred within the local Achievement Manager. An "
                 "internal client-side Achievement Manager error occurred.";
        break;
    case -701:
        result = "An error occurred communicating with the FESL server. An "
                 "internal server-side Achievement Manager error occurred.";
        break;
    case -710:
        result = "You must be connected to the FESL servers to perform this "
                 "function. This award can only be granted by the server.";
        break;
    case -721:
        result = "The user has been awarded this achievement that maximum number "
                 "of times.";
        break;
    case -722:
        result = "The sequence or award group definition cannot be found.";
        break;
    case -720:
        result = "The OfflineAwardTuple object passed is invalid";
        break;
    case -717:
        result = "The specified achievement is not currently awarded to the "
                 "specified user.";
        break;
    case -716:
        result = "The imported offline achievement data is incompatible with the "
                 "current version of the SDK.";
        break;
    case -715:
        result = "The user is already at the lowest level in all of the specified "
                 "sequences and therefore cannot be demoted in any.";
        break;
    case -714:
        result = "The user is already at the highest level in all of the specified "
                 "sequences and therefore cannot be promoted in any.";
        break;
    case -713:
        result = "The user is already at the lowest level in the sequence and "
                 "therefore cannot be demoted.";
        break;
    case -712:
        result = "The user is already at the highest level in the sequence and "
                 "therefore cannot be promoted.";
        break;
    case -711:
        result = "This award can only be removed by the server.";
        break;
    case -706:
        result = "Achievement Manager has not been initialized.";
        break;
    case -703:
        result = "The local offline award data passed to Achievement Manager is "
                 "corrupted.";
        break;
    case 7001:
        result = "One or more input fields is missing.";
        break;
    case 7002:
        result = "The specified blob ID could not be found.";
        break;
    case 7003:
        result = "The specified blob owner could not be found.";
        break;
    case 7004:
        result = "The specified blob owner type is invalid.";
        break;
    case 7005:
        result = "The specified blob type is invalid.";
        break;
    case 7006:
        result = "The specified blob format type is invalid.";
        break;
    case 7007:
        result = "A different blob with the same name already exists for the "
                 "specified owner.";
        break;
    case 7008:
        result = "The blob specified for the thumbnail could not be found.";
        break;
    case 7009:
        result = "The specified locale is invalid.";
        break;
    case 7010:
        result = "The current user does not have permission to perform the "
                 "requested action.";
        break;
    case 7011:
        result = "The creation start date for a search is invalid.";
        break;
    case 7012:
        result = "The creation end date for a search is invalid.";
        break;
    case 7013:
        result = "The creation end date is earlier than the creation start date.";
        break;
    case 7014:
        result = "The update start date for a search is invalid.";
        break;
    case 7015:
        result = "The update end date for a search is invalid.";
        break;
    case 7016:
        result = "The update end date is earlier than the update start date.";
        break;
    case 7017:
        result = "The blob content is invalid.";
        break;
    case 7018:
        result = "The blob content is too large.";
        break;
    case 7019:
        result = "The current user already owns the maximum number of blobs.";
        break;
    case 10003:
        result = "There are no more pending results to return.";
        break;
    case -201:
        result = "Could not connect to a back-end server.";
        break;
    case -202:
        result = "Could not create a socket for communicating with the back-end server.";
        break;
    case -203:
        result = "Could not resolve the host name of a back-end server.";
        break;
    case -220:
        result = "Could not complete the connection silently.";
        break;
    case -211:
        result = "Could not initialize Game Browser.";
        break;
    case -212:
        result = "Could not initialize Club Manager.";
        break;
    case -213:
        result = "The offline award data included in your "
                 "AchievementManagerParameters object is corrupted.";
        break;
    case -230:
        result = "The local  client could not reach the minimum number of ping sites.";
        break;
    case -221:
        result = "Access to online for this user is not allowed (age restriction "
                 "or privileges).";
        break;
    case -105:
        result = "The transaction cannot be executed while in the current service "
                 "state.";
        break;
    case -100:
        result = "The buffer in the transaction object isn't large enough to hold "
                 "the request or response data.";
        break;
    case -104:
        result = "The transaction was cancelled by the client.";
        break;
    case -115:
        result = "A network stack initialization or internal subsystem error occurred.";
        break;
    case -113:
        result = "A FeslDateTime object in the transaction contains invalid data.";
        break;
    case -114:
        result = "Your TitleParameters object contains invalid data.";
        break;
    case -110:
        result = "The HTTPFileService transactor was called with a transaction "
                 "object built with some other service.";
        break;
    case 21: {
        FeslErrorEntry *list = (FeslErrorEntry *)entries;
        for (int i = 0; i < count; ++i)
        {
            switch (list[i].reason)
            {
            case 0:
                result.append("The following supplied information contained some "
                              "invalid characters:");
                break;
            case 2:
                result.append("The following supplied information was too short in length:");
                break;
            case 3:
                result.append("The following supplied information was too long in length:");
                break;
            case 4:
                result.append("The following supplied information must begin with a letter:");
                break;
            case 5:
                result.append("The following information was missing:");
                break;
            case 7:
                result.append("The following supplied information contained either "
                              "disallowed or profane text:");
                break;
            case 8:
                result.append("The following supplied information must contain a "
                              "special character:");
                break;
            case 12:
                result.append("The following supplied information already exists:");
                break;
            case 15:
                result.append("The following supplied information indicates that the "
                              "user is underage and needs consent:");
                break;
            case 16:
                result.append("The following supplied information indicates that the "
                              "user is too young even with consent:");
                break;
            default:
                result.append("The following supplied information was invalid:");
                break;
            }
            result.append("\n");
            ECBase::ECString fieldName(list[i].GetName());
            result.append(fieldName);
            result.append("\n");
        }
        result.append("Please try again.");
        break;
    }
    case -109:
        result = "Calling a blocking transaction from the callback of a "
                 "non-blocking transaction is not permitted.";
        break;
    case -103:
        result = "The request transaction object contains an error (set in the "
                 "response transaction object).";
        break;
    case -111:
        result = "An attempt to send a packet through the shared sender failed. "
                 "Used internally.";
        break;
    case -102:
        result = "The transaction timed out before receiving a response.";
        break;
    case -112:
        result = "The method is not supported on the current platform.";
        break;
    case 4001:
        result = "The specified session ID doesn't exist or is no longer valid.";
        break;
    case 4002:
        result = "This user has already started a game reporting session.";
        break;
    case 4003:
        result = "The reporting session for the specified ID has already ended.";
        break;
    case 4004:
        result = "The maximum number of reporters specified when the session ID "
                 "was generated has already been reached.";
        break;
    case 4005:
        result = "The ranking stat you're attempting to use is not found. The "
                 "specified statistic key name is invalid (, or too long).";
        break;
    case 4006:
        result = "For a TopN transaction, the requested minimum rank is either "
                 "less than 1 or greater than the requested maximum rank.";
        break;
    case 5000:
        result = "The specified record could not be found.";
        break;
    case 5001:
        result = "The named record for the specified owner already exists.";
        break;
    case 5002:
        result = "There was a non-specific problem with the record, such as record "
                 "corruption.";
        break;
    case -5003:
        result = "The owner type for a persistent record must be a player, not a "
                 "club or blob.";
        break;
    case 26:
    case 99:
        result = "A system error occurred. Try again later. If problem persists, "
                 "contact customer support.";
        break;
    case 193:
        result = "The FESL server could not reach the PS3 NP service to complete "
                 "authentication.";
        break;
    case -260:
        result = "The PS3 NP service is unavailable. ";
        break;
    case -263:
        result = "No valid PS3 NP profile could be found. ";
        break;
    case -262:
        result = "A network connection could not be found.";
        break;
    case 192:
        result = "The Xbox Live billing system is unavailable.";
        break;
    case -719:
        result = "Achievement Manager could not be initialized because the local "
                 "user is not signed in to Xbox Live.";
        break;
    case -251:
        result = "The account information for the gamertag used to accept a game "
                 "invite could not be found.";
        break;
    case -254:
        result = "You must install an Xbox Live update before playing online.";
        break;
    case -253:
        result = "The Xbox Live service is busy. Xbox 360 only.";
        break;
    case -252:
        result = "The local user did not sign in to Xbox Live with a valid gamertag";
        break;
    case -250:
        result = "Could not connect to the Xbox Live service.";
        break;
    default:
        ECBase::ECString::Format(&result, L"Error code with no string. (%d)", code);
        break;
    }
    return result;
}

#include "Stub.h"

struct FeslStatData
{
    char name[64];
    float value;
    char text[256];
};

class FeslStatIter
{
  public:
    FeslStatIter *FUN_004233C0(void *result);
    unsigned char FUN_004288E0(FeslStatData &data);

    void *field;
    int value;
    int unk8;
};

// FUNCTION: 0x0047FA60
void OnlineFeatures::OnStatisticReceived(void *result, void *userData)
{
    Stub *statResult = (Stub *)result;
    if (!statResult->IsDwordSet_0x20())
    {
        ECBase::ECString error = GetFeslErrorText(statResult->GetDword_0x20(), 0, 0);
        FeslStatIter iterator;
        iterator.FUN_004233C0(result);

        FeslStatData data;
        data.value = 0.0f;
        data.name[0] = 0;
        data.text[0] = 0;
        while (iterator.FUN_004288E0(data))
        {
            ECBase::ECString name(data.name);
            ECBase::ECString text(data.text);
            ECBase::ECString line;
            ECBase::ECString::Format(&line, L"Stat Name (%s), Stat Value (%f), Stat Text(%s)\n", name.c_str(),
                                     data.value, text.c_str());
            line.ToNarrow();
        }
    }
    else
    {
        ECBase::ECString error = GetFeslErrorText(statResult->GetDword_0x20(), 0, 0);
    }
}
