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

#ifndef NOTIFICATIONCONSUMER_H_
#define NOTIFICATIONCONSUMER_H_

#include "Services_Common.h"

#ifndef NOTIFICATION_SERVICE_PRODUCER
   #define NOTIFICATION_SIGNAL_RECEIVED NOTIFICATION_SIGNAL
#else
   #define NOTIFICATION_SIGNAL_PROD1    AJ_APP_MESSAGE_ID(0 + NUM_PRE_NOTIFICATION_PRODUCER_OBJECTS, 1, 0)
   #define NOTIFICATION_SIGNAL_PROD2    AJ_APP_MESSAGE_ID(1 + NUM_PRE_NOTIFICATION_PRODUCER_OBJECTS, 1, 0)
   #define NOTIFICATION_SIGNAL_PROD3    AJ_APP_MESSAGE_ID(2 + NUM_PRE_NOTIFICATION_PRODUCER_OBJECTS, 1, 0)

   #define NOTIFICATION_SIGNAL_RECEIVED NOTIFICATION_SIGNAL : \
case NOTIFICATION_SIGNAL_PROD1 : \
case NOTIFICATION_SIGNAL_PROD2 : \
case NOTIFICATION_SIGNAL_PROD3
#endif

#define NUM_NOTIFICATION_CONSUMER_OBJECTS 1

#define NOTIFICATION_CONSUMER_ALLAPPOBJECTS  { "*",   NotificationInterfaces },

#define NOTIFICATION_SIGNAL    AJ_PRX_MESSAGE_ID(0 + NUM_PRE_NOTIFICATION_CONSUMER_OBJECTS, 1, 0)
#define SUPERAGENT_SIGNAL      AJ_PRX_MESSAGE_ID(0 + NUM_PRE_NOTIFICATION_CONSUMER_OBJECTS, 2, 0)

#define INTERFACE_GET_PROPERTY AJ_APP_MESSAGE_ID(0 + NUM_PRE_NOTIFICATION_CONSUMER_OBJECTS, 0, AJ_PROP_GET)
#define INTERFACE_SET_PROPERTY AJ_APP_MESSAGE_ID(0 + NUM_PRE_NOTIFICATION_CONSUMER_OBJECTS, 0, AJ_PROP_SET)

#define GET_NOTIFICATION_VERSION_PROPERTY AJ_APP_PROPERTY_ID(0 + NUM_PRE_NOTIFICATION_CONSUMER_OBJECTS, 1, 1)
#define GET_SUPERAGENT_VERSION_PROPERTY   AJ_APP_PROPERTY_ID(0 + NUM_PRE_NOTIFICATION_CONSUMER_OBJECTS, 2, 1)

#define NUMALLOWEDCUSTOMATTRIBUTES 10
#define NUMALLOWEDTEXTS         10
#define NUMALLOWEDRICHNOTS      10

#define UUID_LENGTH 16

extern const AJ_InterfaceDescription NotificationInterfaces[];
extern const AJ_InterfaceDescription SuperagentInterfaces[];
extern const AJ_InterfaceDescription AllInterfaces[];

extern const AJ_Object AllAppObject;
extern const AJ_Object SuperAgentObject;
extern const AJ_Object NotificationAppObject;

/**
 * SetSignalRule, to add the correct filter for the required interface
 * @param bus
 * @param superAgentMode
 * @param senderBusName
 * @return status
 */
extern AJ_Status SetSignalRules(AJ_BusAttachment* bus, int8_t superAgentMode, const char* senderBusName);

/**
 * HandleNotifyMsgObj - receives message, unmarshals it and calls handleNotify
 * @param msg
 * @return
 */
extern AJ_Status HandleNotifyMsgObj(AJ_Message* msg);

/**
 * GetNotificationProperty
 * @param replyMsg
 * @param propId
 * @param context
 * @return the Alljoyn status
 */
extern AJ_Status GetInterfaceProperty(AJ_Message* replyMsg, uint32_t propId, void* context);

/**
 * SetNotificationProperty
 * @param replyMsg
 * @param propId
 * @param context
 * @return the Alljoyn status
 */
extern AJ_Status SetInterfaceProperty(AJ_Message* replyMsg, uint32_t propId, void* context);

/*
 * Functions that the application needs to implement
 */

/**
 * Initialize the Notification Service
 */
void Consumer_Init();

/**
 * Start the Consumer Service
 */
AJ_Status Consumer_StartService(AJ_BusAttachment* bus, const char* busAddress, uint32_t timeout, uint8_t connected);

/**
 * Function called after service connects
 * @param bus
 */
void Consumer_ConnectedHandler(AJ_BusAttachment* bus);


/**
 * If idle, do work
 * @param bus
 */
void Consumer_IdleConnectedHandler(AJ_BusAttachment* bus);

/**
 * Process the message received
 * @param bus
 * @param msg
 * @param msgStatus
 * @return status - was message handled
 */
Service_Status Consumer_MessageProcessor(AJ_BusAttachment* bus, AJ_Message* msg, AJ_Status*msgStatus);

/**
 * Notify that the session was accepted
 * @param sessionId
 * @param senderBusName
 * @return status - was message handled
 */
Service_Status Consumer_NotifySessionAccepted(uint32_t sessionId, const char*senderBusName);

/*!
   \brief struct that holds the notification content
 */
typedef struct {
    uint16_t messageType;                       /**< messageType One of \ref INFO, \ref WARNING, or \ref EMERGENCY */
    uint32_t messageId;                         /**< message id */
    int8_t numCustomAttributes;                 /**< numCustomAttributes number of custom Attributs */
    struct keyValue*customAttributes;           /**< customAttributes Custom attributs */
    int8_t numTexts;                            /**< numTexts number of versions of the notification text */
    struct keyValue*texts;                      /**< texts The text of the notificaiton, one entry per language */
    int8_t numAudioUrls;                        /**< numAudioUrls The number of audio URLs sent */
    struct keyValue*richAudioUrls;              /**< richAudioUrls The audio URLs, one per language */
    const char* richIconUrl;                    /**< richIconUrl A URL for an icon to be displayed along with the notification */
    const char* richIconObjectPath;             /**< richIconObjectPath The AllJoyn object path of an accompanying icons object */
    const char* richAudioObjectPath;            /**< richAudioObjectPath The AllJoyn object path of an accompanying audio object */
    const char* controlPanelServiceObjectPath;  /**< controlPanelServiceObjectPath The AllJoyn object path of an accompanying Control Panel Service object */
    uint16_t ttl;                               /**< ttl TTL (in seconds) for how long this notification will persist on the bus */
} consumer_notificaiton;

/**
 * HandleNotify implemented by the application
 * @param protoVer
 * @param messageId
 * @param notificaitonContent
 * @param deviceId
 * @param deviceName
 * @param appId
 * @param appName
 * @return status success/failure
 */
extern AJ_Status HandleNotify(uint16_t protoVer,
                              uint32_t messageId,
                              consumer_notificaiton*notificaitonContent,
                              const char* deviceId,
                              const char* deviceName,
                              const char* appId,
                              const char* appName);

/**
 * Finish Consumer - called when bus disconnects
 * @param bus
 */
void Consumer_Finish(AJ_BusAttachment* bus);

#endif /* NOTIFICATIONCONSUMER_H_ */


