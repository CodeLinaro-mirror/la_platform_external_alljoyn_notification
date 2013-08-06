/******************************************************************************
 * Copyright 2013, Qualcomm Innovation Center, Inc.
 *
 *    All rights reserved.
 *    This file is licensed under the 3-clause BSD license in the NOTICE.txt
 *    file for this project. A copy of the 3-clause BSD license is found at:
 *
 *        http://opensource.org/licenses/BSD-3-Clause.
 *
 *    Unless required by applicable law or agreed to in writing, software
 *    distributed under the license is distributed on an "AS IS" BASIS,
 *    WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 *    See the license for the specific language governing permissions and
 *    limitations under the license.
 ******************************************************************************/

//#include "alljoyn/notification/NotificationCommon.h"
#include "alljoyn/notification/NotificationConsumer.h"
#include "aj_debug.h"
#include "alljoyn/notification/common.h"

/**
 * Definitions
 */
#define RICH_CONTENT_ICON_URL_ATTRIBUTE_KEY             0
#define RICH_CONTENT_AUDIO_URL_ATTRIBUTE_KEY            1
#define RICH_CONTENT_ICON_OBJECT_PATH_ATTRIBUTE_KEY     2
#define RICH_CONTENT_AUDIO_OBJECT_PATH_ATTRIBUTE_KEY    3
#define CONTROLPANELSERVICE_OBJECT_PATH_ATTRIBUTE_KEY   4

#define NUM_MESSAGE_TYPES 3

#define CHECK(x) if ((status = (x)) != AJ_OK) { break; }

/**
 * Static non consts.
 */
static const char InterfaceName[]            = "org.alljoyn.Notification";
static const char SignalName[]               = "!notify >q >i >q >s >s >ay >s >a{iv} >a{ss} >a(ss)";
static const char Version[]                  = "@Version>q";

static const uint16_t version = 1;

/**
 * The interface name followed by the method signatures.
 *
 * See also .\inc\aj_introspect.h
 */
static const char* NotificationInterface[] = {
    InterfaceName,                           /*The first entry is the interface name.*/
    SignalName,                              /*Signal at index 0 - See above for signature*/
    Version,
    NULL
};

/**
 * A NULL terminated collection of all interfaces.
 */
const AJ_InterfaceDescription NotificationInterfaces[] = {
    AJ_PropertiesIface,
    NotificationInterface,
    NULL
};

/**
 * Static constants.
 */
static const char SuperagentInterfaceName[]  = "org.alljoyn.Notification.Superagent";

char* notificationMatch = "sessionless='t',interface='org.alljoyn.Notification'";
char* superAgentMatch = "sessionless='t',interface='org.alljoyn.Notification.Superagent'";

static const char* SuperagentInterface[] = {
    SuperagentInterfaceName,
    SignalName,
    Version,
    NULL
};

/**
 * A NULL terminated collection of all interfaces.
 */
const AJ_InterfaceDescription SuperagentInterfaces[] = {
    AJ_PropertiesIface,
    SuperagentInterface,
    NULL
};

const AJ_InterfaceDescription AllInterfaces[] = {
    AJ_PropertiesIface,
    NotificationInterface,
    SuperagentInterface,
    NULL
};

const AJ_Object AllAppObject          = { "*",   AllInterfaces };
const AJ_Object SuperAgentObject      = { "*",   SuperagentInterfaces };
const AJ_Object NotificationAppObject = { "*",   NotificationInterfaces };

struct keyValue textsRecd[NUMALLOWEDTEXTS], customAttributesRecd[NUMALLOWEDCUSTOMATTRIBUTES], richAudiosRecd[NUMALLOWEDRICHNOTS];

AJ_Status BusSetSignalRule(AJ_BusAttachment* bus, const char* ruleString, uint8_t rule)
{
    AJ_Status status;
    AJ_Message msg;
    uint32_t msgId = (rule == AJ_BUS_SIGNAL_ALLOW) ? AJ_METHOD_ADD_MATCH : AJ_METHOD_REMOVE_MATCH;

    status = AJ_MarshalMethodCall(bus, &msg, msgId, AJ_DBusDestination, 0, AJ_FLAG_NO_REPLY_EXPECTED, UNMARSHAL_TIMEOUT);
    if (status == AJ_OK) {
        uint32_t sz = 0;
        uint8_t nul = 0;
        sz = (uint32_t)strlen(ruleString);
        status = AJ_DeliverMsgPartial(&msg, sz + 5);
        AJ_MarshalRaw(&msg, &sz, 4);
        AJ_MarshalRaw(&msg, ruleString, strlen(ruleString));
        AJ_MarshalRaw(&msg, &nul, 1);
    }
    if (status == AJ_OK) {
        status = AJ_DeliverMsg(&msg);
    }

    return status;
}

AJ_Status SetSignalRules(AJ_BusAttachment* bus, int8_t superAgentMode, const char* senderBusName)
{
    AJ_Status status;

    AJ_Printf("Running SetSignalRules.\n");
    if (senderBusName == 0) {
        AJ_Printf("Running SetSignalRules - Adding Notification interface.\n");

        status = BusSetSignalRule(bus, notificationMatch, AJ_BUS_SIGNAL_ALLOW);
        if (status != AJ_OK) {
            AJ_Printf("Could not set Notification Interface AddMatch\n");
            return status;
        }

        if (superAgentMode) {
            AJ_Printf("Running SetSignalRules - Adding Superagent interface.\n");
            status = BusSetSignalRule(bus, superAgentMatch, AJ_BUS_SIGNAL_ALLOW);
            if (status != AJ_OK) {
                AJ_Printf("Could not set Notification Interface AddMatch\n");
                return status;
            }
        }
    } else {
        AJ_Printf("Running SetSignalRules with sender bus name.\n");

        AJ_Printf("Removing Notification match.\n");
        status = BusSetSignalRule(bus, notificationMatch, AJ_BUS_SIGNAL_DENY);
        if (status != AJ_OK) {
            AJ_Printf("Could not remove Notification Interface match\n");
            return status;
        }

        char senderMatch[100];
        snprintf(senderMatch, 100, "%s%s%s%s", superAgentMatch, ",sender='", senderBusName, "'");
        AJ_Printf("Re-adding superagent match with sender bus name %s.\n", senderBusName);

        status = BusSetSignalRule(bus, senderMatch, AJ_BUS_SIGNAL_ALLOW);
        if (status != AJ_OK) {
            AJ_Printf("Could not add SuperAgent specific match\n");
            return status;
        }

        AJ_Printf("Removing Superagent match.\n");
        status = BusSetSignalRule(bus, superAgentMatch, AJ_BUS_SIGNAL_DENY);
        if (status != AJ_OK) {
            AJ_Printf("Could not remove SuperAgent Interface match\n");
            return status;
        }
    }

    return status;
}

AJ_Status HandleNotifyMsgObj(AJ_Message* msg)
{
    AJ_Status status;
    uint16_t protoVer;
    consumer_notificaiton notificationContent;

    uint32_t messageId;
    char* deviceId;
    char* deviceName;
    char appId[UUID_LENGTH * 2 + 1];
    char* appName;

    AJ_Arg attrbtArray;
    AJ_Arg appIdArray;
    AJ_Arg customAttributeArray;
    AJ_Arg notTextArray;
    AJ_Arg richAudioArray;

    notificationContent.numCustomAttributes = 0;
    notificationContent.numTexts = 0;
    notificationContent.numAudioUrls = 0;
    notificationContent.richIconUrl = "";
    notificationContent.richIconObjectPath = "";
    notificationContent.richAudioObjectPath = "";
    notificationContent.controlPanelServiceObjectPath = "";


    do {
        CHECK(AJ_UnmarshalArgs(msg, "q", &protoVer));

        CHECK(AJ_UnmarshalArgs(msg, "i", &messageId));

        CHECK(AJ_UnmarshalArgs(msg, "q", &notificationContent.messageType));

        CHECK(AJ_UnmarshalArgs(msg, "s", &deviceId));

        CHECK(AJ_UnmarshalArgs(msg, "s", &deviceName));

        CHECK(AJ_UnmarshalArg(msg, &appIdArray));

        size_t appIdLen = ((appIdArray.len > UUID_LENGTH) ? UUID_LENGTH : appIdArray.len) * 2 + 1;
        CHECK(AJ_RawToHex(appIdArray.val.v_byte, appIdArray.len, appId, appIdLen));

        CHECK(AJ_UnmarshalArgs(msg, "s", &appName));

        CHECK(AJ_UnmarshalContainer(msg, &attrbtArray, AJ_ARG_ARRAY));

        while (1) {
            AJ_Arg dictArg;
            int32_t attrbtKey;
            const char* variantSig;

            status = AJ_UnmarshalContainer(msg, &dictArg, AJ_ARG_DICT_ENTRY);
            if (status == AJ_ERR_NO_MORE) {
                AJ_UnmarshalCloseContainer(msg, &attrbtArray);
                break;
            } else if (status) {
                break;
            }

            status = AJ_UnmarshalArgs(msg, "i", &attrbtKey);
            status = AJ_UnmarshalVariant(msg, &variantSig);
            switch (attrbtKey) {
            case RICH_CONTENT_ICON_URL_ATTRIBUTE_KEY:
            {
                CHECK(AJ_UnmarshalArgs(msg, "s", &notificationContent.richIconUrl));
            }
            break;

            case RICH_CONTENT_ICON_OBJECT_PATH_ATTRIBUTE_KEY:
            {
                CHECK(AJ_UnmarshalArgs(msg, "s", &notificationContent.richIconObjectPath));
            }
            break;

            case RICH_CONTENT_AUDIO_OBJECT_PATH_ATTRIBUTE_KEY:
            {
                CHECK(AJ_UnmarshalArgs(msg, "s", &notificationContent.richAudioObjectPath));
            }
            break;

            case CONTROLPANELSERVICE_OBJECT_PATH_ATTRIBUTE_KEY:
            {
                CHECK(AJ_UnmarshalArgs(msg, "s", &notificationContent.controlPanelServiceObjectPath));
            }
            break;

            case RICH_CONTENT_AUDIO_URL_ATTRIBUTE_KEY:
            {
                CHECK(AJ_UnmarshalContainer(msg, &richAudioArray, AJ_ARG_ARRAY));

                while (1) {
                    AJ_Arg structArg;
                    char* urlLanguage;
                    char* urlText;

                    status = AJ_UnmarshalContainer(msg, &structArg, AJ_ARG_STRUCT);
                    if (status == AJ_ERR_NO_MORE) {
                        AJ_UnmarshalCloseContainer(msg, &richAudioArray);
                        break;
                    } else if (status) {
                        break;
                    }

                    status = AJ_UnmarshalArgs(msg, "ss", &urlLanguage, &urlText);

                    if (notificationContent.numAudioUrls < NUMALLOWEDRICHNOTS) {         // if it doesn't fit we just skip
                        richAudiosRecd[notificationContent.numAudioUrls].key   = urlLanguage;
                        richAudiosRecd[notificationContent.numAudioUrls].value = urlText;
                    }

                    notificationContent.numAudioUrls++;
                    status = AJ_UnmarshalCloseContainer(msg, &structArg);
                }
                notificationContent.richAudioUrls = richAudiosRecd;
            }
            break;

            default:
                AJ_Printf("Something went wrong - Could not unmarshal\n");
                return AJ_ERR_NO_MATCH;
            }
            status = AJ_UnmarshalCloseContainer(msg, &dictArg);
        }

        if (status && status != AJ_ERR_NO_MORE)
            break;

        CHECK(AJ_UnmarshalContainer(msg, &customAttributeArray, AJ_ARG_ARRAY));

        while (1) {
            AJ_Arg customAttributeDictArg;
            char* customKey;
            char* customVal;

            status = AJ_UnmarshalContainer(msg, &customAttributeDictArg, AJ_ARG_DICT_ENTRY);
            if (status == AJ_ERR_NO_MORE) {
                AJ_UnmarshalCloseContainer(msg, &customAttributeArray);
                break;
            } else if (status) {
                break;
            }

            status = AJ_UnmarshalArgs(msg, "ss", &customKey, &customVal);

            if (notificationContent.numCustomAttributes < NUMALLOWEDCUSTOMATTRIBUTES) { // if it doesn't fit we just skip
                customAttributesRecd[notificationContent.numCustomAttributes].key   = customKey;
                customAttributesRecd[notificationContent.numCustomAttributes].value = customVal;
            }

            notificationContent.numCustomAttributes++;
            status = AJ_UnmarshalCloseContainer(msg, &customAttributeDictArg);
        }
        notificationContent.customAttributes = customAttributesRecd;

        if (status && status != AJ_ERR_NO_MORE)
            break;

        CHECK(AJ_UnmarshalContainer(msg, &notTextArray, AJ_ARG_ARRAY));

        while (1) {
            AJ_Arg structArg;
            char* notificationLanguage;
            char* notificationText;

            status = AJ_UnmarshalContainer(msg, &structArg, AJ_ARG_STRUCT);
            if (status == AJ_ERR_NO_MORE) {
                AJ_UnmarshalCloseContainer(msg, &notTextArray);
                break;
            } else if (status) {
                break;
            }

            status = AJ_UnmarshalArgs(msg, "ss", &notificationLanguage, &notificationText);

            if (notificationContent.numTexts < NUMALLOWEDTEXTS) { // if it doesn't fit we just skip
                textsRecd[notificationContent.numTexts].key   = notificationLanguage;
                textsRecd[notificationContent.numTexts].value = notificationText;
            }

            notificationContent.numTexts++;
            status = AJ_UnmarshalCloseContainer(msg, &structArg);
        }
        notificationContent.texts = textsRecd;
        if (status && status != AJ_ERR_NO_MORE)
            break;

    } while (0);

    if (status && status != AJ_ERR_NO_MORE) {
        AJ_Printf("Handle Notification failed: '%s'\n", AJ_StatusText(status));
    } else {
        status = HandleNotify(protoVer, messageId, &notificationContent, deviceId, deviceName, appId, appName);
    }
    return status;
}

AJ_Status GetInterfaceProperty(AJ_Message* replyMsg, uint32_t propId, void* context)
{
    AJ_Status status = AJ_ERR_UNEXPECTED;

    switch (propId) {
    case GET_NOTIFICATION_VERSION_PROPERTY:
    case GET_SUPERAGENT_VERSION_PROPERTY:
        status = AJ_MarshalArgs(replyMsg, "q", version);
        break;
    }
    return status;
}

AJ_Status SetInterfaceProperty(AJ_Message* replyMsg, uint32_t propId, void* context)
{
    return AJ_ERR_DISALLOWED;
}
