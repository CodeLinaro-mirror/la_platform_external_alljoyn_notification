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

#include <alljoyn/notification/ProducerSample.h>
#include <alljoyn/notification/producer_sample_util.h>
#include <alljoyn/notification/NotificationProducer.h>

#define NUM_CUSTOMS 2
#define NUM_TEXTS   2
#define NUM_RICH_AUDIO 2
#define MESSAGES_INTERVAL 16

/**
 * Static non consts - sample application specirfic
 */
const static char* lang1  = "en";
const static char* lang2 = "de-AT";
const static char* hello1 = "Hello AJL World";
const static char* hello2 = "Hallo AJL Welt";
const static char* onKey = "On";
const static char* offKey = "Off";
const static char* HelloVal = "Hello";
const static char* GoodbyeVal = "Goodbye";
const static char* Audio1URL = "http://www.getAudio1.org";
const static char* Audio2URL = "http://www.getAudio2.org";
const static char* Icon1URL = "http://www.getIcon1.org";
const static char* controlPanelServiceObjectPath = "/ControlPanel/MyDevice/areYouSure";
const static char* richIconObjectPath = "/icon/MyDevice";
const static char* richAudioObjectPath = "/audio/MyDevice";
static int8_t inputMode;
static uint16_t isMessageTime = 0;
static notification notificationContent;
struct keyValue textToSend[NUM_TEXTS], customAttributesToSend[NUM_CUSTOMS], richAudioUrls[NUM_RICH_AUDIO];


/**
 * Initial the Notifications that will be used during this sample app
 */
static void InitNotification()
{
    notificationContent.messageType = INFO;

    notificationContent.numCustomAttributes = NUM_CUSTOMS;
    customAttributesToSend[0].key   = onKey;
    customAttributesToSend[0].value = HelloVal;
    customAttributesToSend[1].key   = offKey;
    customAttributesToSend[1].value = GoodbyeVal;
    notificationContent.customAttributes = customAttributesToSend;

    notificationContent.numTexts = NUM_TEXTS;
    textToSend[0].key   = lang1;
    textToSend[0].value = hello1;
    textToSend[1].key   = lang2;
    textToSend[1].value = hello2;
    notificationContent.texts = textToSend;

    notificationContent.numAudioUrls = NUM_RICH_AUDIO;
    richAudioUrls[0].key   = lang1;
    richAudioUrls[0].value = Audio1URL;
    richAudioUrls[1].key   = lang2;
    richAudioUrls[1].value = Audio2URL;
    notificationContent.richAudioUrls = richAudioUrls;

    notificationContent.richIconUrl = Icon1URL;
    notificationContent.richIconObjectPath = richIconObjectPath;
    notificationContent.richAudioObjectPath = richAudioObjectPath;
    notificationContent.controlPanelServiceObjectPath = controlPanelServiceObjectPath;

    notificationContent.ttl = 20000; // mandatory seconds
}

/**
 * Initialize service
 */
void Producer_Init()
{
    Producer_SetupEnv(&inputMode);
    InitNotification();
}

AJ_Status Producer_ConnectedHandler(AJ_BusAttachment* bus)
{
    //Service function stub
    return AJ_OK;
}

/**
 * Meant to simulate scenario where sometimes Notifications are set when
 * Send Notification is called and sometimes not.
 * Sets the notification every MESSAGES_INTERVAL time
 */
static void PossiblySetNotifications()
{
    if (isMessageTime == 0) {
        if (!inputMode) {
            notificationContent.controlPanelServiceObjectPath = ((notificationContent.controlPanelServiceObjectPath == NULL) ? controlPanelServiceObjectPath : NULL); // Toggle notification with action ON/OFF
            ProducerSetNotification(&notificationContent);
        } else
            GetNotificationFromUser();
    }

    if (++isMessageTime == MESSAGES_INTERVAL)
        isMessageTime = 0;
}

void Producer_DoWork(AJ_BusAttachment* bus)
{
    PossiblySetNotifications();
    ProducerSendNotifications();
    if (inputMode)
        PossiblyDeleteNotification(isMessageTime);
}

Service_Status Producer_MessageProcessor(AJ_BusAttachment* bus, AJ_Message* msg, AJ_Status*msgStatus)
{
    Service_Status service_Status = SERVICE_STATUS_NOT_HANDLED;

    switch (msg->msgId) {
    case EMERGENCY_NOTIFICATION_GET_PROPERTY:
    case WARNING_NOTIFICATION_GET_PROPERTY:
    case INFO_NOTIFICATION_GET_PROPERTY:
        *msgStatus = AJ_BusPropGet(msg, ProducerPropGetHandler, NULL);
        service_Status = SERVICE_STATUS_HANDLED;
        break;

    case EMERGENCY_NOTIFICATION_SET_PROPERTY:
    case WARNING_NOTIFICATION_SET_PROPERTY:
    case INFO_NOTIFICATION_SET_PROPERTY:
        *msgStatus = AJ_BusPropSet(msg, ProducerPropSetHandler, NULL);
        service_Status = SERVICE_STATUS_HANDLED;
        break;

    default:
        break;
    }
    return service_Status;
}

void Producer_Finish(AJ_BusAttachment* bus)
{
    //Service function stub
    return;
}
