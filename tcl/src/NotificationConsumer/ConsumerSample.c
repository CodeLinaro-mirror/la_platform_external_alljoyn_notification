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

#include "alljoyn/notification/ConsumerSample.h"
#include "alljoyn/notification/consumer_sample_util.h"

static int8_t superAgentMode = 1;

void Consumer_Init()
{
    Consumer_SetupEnv(&superAgentMode);
    ProxyObjects[NUM_PRE_NOTIFICATION_CONSUMER_OBJECTS] = superAgentMode ? AllAppObject : NotificationAppObject;
}

AJ_Status Consumer_StartService(AJ_BusAttachment* bus, const char* busAddress, uint32_t timeout, uint8_t connected)
{
    AJ_Status status = AJ_OK;
    while (TRUE) {
        if (!connected) {
            AJ_Printf("Attempting to connect to bus '%s'\n", busAddress);
            status = AJ_Connect(bus, busAddress, CONNECT_TIMEOUT);

            if (status != AJ_OK) {
                AJ_Printf("Failed to connect to bus '%s', sleeping for %d seconds...\n", busAddress, CONNECT_PAUSE / 1000);
                AJ_Sleep(CONNECT_PAUSE);
                continue;
            }
            AJ_Printf("Connected successfully\n");
            isBusConnected = TRUE;
        }
        break;
    }
    ;
    return status;
}

void Consumer_ConnectedHandler(AJ_BusAttachment* bus)
{
    SetSignalRules(bus, superAgentMode, 0);
    return;
}

Service_Status Consumer_NotifySessionAccepted(uint32_t sessionId, const char*senderBusName)
{
    return SERVICE_STATUS_NOT_HANDLED;
}

Service_Status Consumer_MessageProcessor(AJ_BusAttachment* bus, AJ_Message* msg, AJ_Status*msgStatus)
{
    switch (msg->msgId) {
    case NOTIFICATION_SIGNAL_RECEIVED:
        AJ_Printf("Received Producer signal.\n");
        HandleNotifyMsgObj(msg);
        break;

    case SUPERAGENT_SIGNAL:
        AJ_Printf("Received Superagent Signal.\n");
        *msgStatus = SetSignalRules(bus, superAgentMode, msg->sender);
        if (AJ_OK == *msgStatus) {
            ProxyObjects[NUM_PRE_NOTIFICATION_CONSUMER_OBJECTS] = SuperAgentObject;
        }
        HandleNotifyMsgObj(msg);
        break;

    case INTERFACE_GET_PROPERTY:
        *msgStatus = AJ_BusPropGet(msg, GetInterfaceProperty, NULL);
        break;

    case INTERFACE_SET_PROPERTY:
        *msgStatus = AJ_BusPropSet(msg, SetInterfaceProperty, NULL);
        break;

    default:
        return SERVICE_STATUS_NOT_HANDLED;
    }
    return SERVICE_STATUS_HANDLED;
}

void Consumer_IdleConnectedHandler(AJ_BusAttachment* bus)
{
    //Service function stub
    return;
}

void Consumer_Finish(AJ_BusAttachment* bus)
{
    //Service function stub
    return;
}

AJ_Status HandleNotify(uint16_t protoVer,
                       uint32_t messageId,
                       consumer_notificaiton*notificationContent,
                       const char* deviceId,
                       const char* deviceName,
                       const char* appId,
                       const char* appName)
{
    AJ_Printf("******************** Begin New Message Received ********************\n");
    AJ_Printf("Message Id: %d\nDevice Id: %s\nDevice Name: %s\nApp Id: %s\nApp Name: %s\nMessage Type: %d\n",
              messageId, deviceId, deviceName, appId, appName, notificationContent->messageType);

    int8_t indx;

    for (indx = 0; indx < notificationContent->numTexts; indx++) {
        AJ_Printf("Language: %s  Message: %s.\n", notificationContent->texts[indx].key, notificationContent->texts[indx].value);
    }

    AJ_Printf("Other parameters included:\n");
    for (indx = 0; indx < notificationContent->numCustomAttributes; indx++) {
        AJ_Printf("Custom Attribute Key: %s  Custom Attribute Value: %s\n", notificationContent->customAttributes[indx].key, notificationContent->customAttributes[indx].value);
    }

    if (notificationContent->richIconUrl != 0 && strlen(notificationContent->richIconUrl) > 0) {
        AJ_Printf("Rich Content Icon Url: %s\n", notificationContent->richIconUrl);
    }

    if (notificationContent->numAudioUrls) {
        AJ_Printf("******************** Begin Rich Audio Content ********************\n");
        for (indx = 0; indx < notificationContent->numAudioUrls; indx++) {
            AJ_Printf("Language: %s  Audio URL %s\n", notificationContent->richAudioUrls[indx].key, notificationContent->richAudioUrls[indx].value);
        }
        AJ_Printf("******************** End Rich Audio Content ********************\n");
    }

    if (notificationContent->richIconObjectPath != 0 && strlen(notificationContent->richIconObjectPath) > 0) {
        AJ_Printf("Rich Content Icon Object Path: %s\n", notificationContent->richIconObjectPath);
    }

    if (notificationContent->richAudioObjectPath != 0 && strlen(notificationContent->richAudioObjectPath) > 0) {
        AJ_Printf("Rich Content Audio Object Path: %s\n", notificationContent->richAudioObjectPath);
    }

    if (notificationContent->controlPanelServiceObjectPath != 0 && strlen(notificationContent->controlPanelServiceObjectPath) > 0) {
        AJ_Printf("ControlPanelService object path: %s\n", notificationContent->controlPanelServiceObjectPath);
    }

    AJ_Printf("******************** End New Message Received ********************\n");

    return AJ_OK;
}
