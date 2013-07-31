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

// _GNU_SOURCE for asAJ_Printf (see man asAJ_Printf)
#ifndef _GNU_SOURCE
#define _GNU_SOURCE
#endif

#include "alljoyn/notification/NotificationConsumer.h"
#include "aj_debug.h"

/**
 * Definitions
 */
#define RICHNOTIFICATION_ICON_URL_KEY                 0
#define RICHNOTIFICATION_AUDIO_URL_KEY                1
#define RICHNOTIFICATION_ICON_OBJECTPATH_KEY          2
#define RICHNOTIFICATION_AUDIO_OBJECTPATH_KEY         3
#define CONTOLPANELSERVICE_OBJECT_PATH_ATTRIBUTE_KEY  4

#define NUM_MESSAGE_TYPES 3

#define CHECK(x) if ((status = (x)) != AJ_OK) { break; }

/**
 * Static constants.
 */
static const char InterfaceName[]            = "org.alljoyn.Notification";
static const char SuperagentInterfaceName[]  = "org.alljoyn.Notification.Superagent";
static const char SignalName[]               = "!notify >q >i >q >s >s >ay >s >a{iv} >a{ss} >a(ss)";
static const char Version[]                  = "@Version>q";

char* notificationMatch = "sessionless='t',interface='org.alljoyn.Notification'";
char* superAgentMatch = "sessionless='t',interface='org.alljoyn.Notification.Superagent'";

static const uint16_t version = 1;

static const char* NotificationInterface[] = {
    InterfaceName,
    SignalName,
    Version,
    NULL
};

static const char* SuperagentInterface[] = {
    SuperagentInterfaceName,
    SignalName,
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
    uint16_t messageType;

    uint32_t messageId;
    char* deviceId;
    char* deviceName;
    char appId[UUID_LENGTH * 2 + 1];
    char* appName;
    char* richIconUrl = 0;
    char* controlPanelServiceObjectPath = 0;

    int8_t numCustomAttributes = 0;
    int8_t numTexts = 0;
    int8_t numRichAudioUrls = 0;

    AJ_Arg attrbtArray;
    AJ_Arg appIdArray;
    AJ_Arg customAttributeArray;
    AJ_Arg notTextArray;
    AJ_Arg richAudioArray;

    do {
        CHECK(AJ_UnmarshalArgs(msg, "q", &protoVer));

        CHECK(AJ_UnmarshalArgs(msg, "i", &messageId));

        CHECK(AJ_UnmarshalArgs(msg, "q", &messageType));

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
            case RICHNOTIFICATION_ICON_URL_KEY:
                {
                    CHECK(AJ_UnmarshalArgs(msg, "s", &richIconUrl));
                }
                break;

            case CONTOLPANELSERVICE_OBJECT_PATH_ATTRIBUTE_KEY:
                {
                    CHECK(AJ_UnmarshalArgs(msg, "s", &controlPanelServiceObjectPath));
                }
                break;

            case RICHNOTIFICATION_AUDIO_URL_KEY:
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

                        if (numRichAudioUrls < NUMALLOWEDRICHNOTS) {     // if it doesn't fit we just skip
                            richAudiosRecd[numRichAudioUrls].key   = urlLanguage;
                            richAudiosRecd[numRichAudioUrls].value = urlText;
                        }

                        numRichAudioUrls++;
                        status = AJ_UnmarshalCloseContainer(msg, &structArg);
                    }
                }
                break;

            default:
                AJ_Printf("Something went wrong - Could not unmarshal");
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

            if (numCustomAttributes < NUMALLOWEDCUSTOMATTRIBUTES) { // if it doesn't fit we just skip
                customAttributesRecd[numCustomAttributes].key   = customKey;
                customAttributesRecd[numCustomAttributes].value = customVal;
            }

            numCustomAttributes++;
            status = AJ_UnmarshalCloseContainer(msg, &customAttributeDictArg);
        }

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

            if (numTexts < NUMALLOWEDTEXTS) { // if it doesn't fit we just skip
                textsRecd[numTexts].key   = notificationLanguage;
                textsRecd[numTexts].value = notificationText;
            }

            numTexts++;
            status = AJ_UnmarshalCloseContainer(msg, &structArg);
        }

        if (status && status != AJ_ERR_NO_MORE)
            break;

    } while (0);

    if (status && status != AJ_ERR_NO_MORE) {
        AJ_Printf("Handle Notification failed: '%s'\n", AJ_StatusText(status));
    } else {
        status = HandleNotify(protoVer, messageId, messageType, deviceId, deviceName, appId, appName,
                              numCustomAttributes, customAttributesRecd, numTexts, textsRecd, numRichAudioUrls, richAudiosRecd, richIconUrl, controlPanelServiceObjectPath);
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
