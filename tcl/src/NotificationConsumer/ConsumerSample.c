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
    AJ_Printf("Received Message, printing it out\n");
    AJ_Printf("*********************************\n");
    AJ_Printf("messageId: %d. DeviceId: %s. DeviceName: %s AppId: %s. AppName: %s MessageType: %d\n",
              messageId, deviceId, deviceName, appId, appName, notificationContent->messageType);

    int8_t indx;

    for (indx = 0; indx < notificationContent->numTexts; indx++) {
        AJ_Printf("#%d: Notification Language: %s. Notification Text: %s.\n", indx + 1, notificationContent->texts[indx].key, notificationContent->texts[indx].value);
    }

    for (indx = 0; indx < notificationContent->numCustomAttributes; indx++) {
        AJ_Printf("#%d: Custom Attribute Key: %s. Custom Attribute Value: %s.\n", indx + 1, notificationContent->customAttributes[indx].key, notificationContent->customAttributes[indx].value);
    }

    if (notificationContent->richIconUrl != 0 && strlen(notificationContent->richIconUrl) > 0) {
        AJ_Printf("*** Received Rich Icon Url, printing it out ***\n%s\n", notificationContent->richIconUrl);
    }

    for (indx = 0; indx < notificationContent->numAudioUrls; indx++) {
        AJ_Printf("#%d: Rich Audio Language: %s. Rich Audio URL %s.\n", indx + 1, notificationContent->richAudioUrls[indx].key, notificationContent->richAudioUrls[indx].value);
    }

    if (notificationContent->richIconObjectPath != 0 && strlen(notificationContent->richIconObjectPath) > 0) {
        AJ_Printf("*** Received icon object path, printing it out ***\n%s\n", notificationContent->richIconObjectPath);
    }

    if (notificationContent->richAudioObjectPath != 0 && strlen(notificationContent->richAudioObjectPath) > 0) {
        AJ_Printf("*** Received audio object path, printing it out ***\n%s\n", notificationContent->richAudioObjectPath);
    }

    if (notificationContent->controlPanelServiceObjectPath != 0 && strlen(notificationContent->controlPanelServiceObjectPath) > 0) {
        AJ_Printf("*** Received control panel service object path, printing it out ***\n%s\n", notificationContent->controlPanelServiceObjectPath);
    }

    return AJ_OK;
}
