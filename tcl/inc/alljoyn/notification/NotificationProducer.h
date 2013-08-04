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

/*! \addtogroup PRODUCER Notification Producer
 *
 * @{
 * \details Functions and variables that assist in writing Notification Producers
 * \example ProducerSample.c
 */

#ifndef NOTIFICATIONPRODUCER_H_
#define NOTIFICATIONPRODUCER_H_

//#include "alljoyn/notification/NotificationCommon.h"
#include "Services_Common.h"

/*!
   \brief Constant for messageType  parameter to \ref SetNotification
 */
#define EMERGENCY 0

/*!
   \brief Constant for messageType  parameter to \ref SetNotification
 */
#define WARNING   1

/*!
   \brief Constant for messageType  parameter to \ref SetNotification
 */
#define INFO      2

/*!
   \brief Get Property event for Emergency NotificationService object
   \details
   \dontinclude ProducerSample.c
   \skip switch (msg->msgId)
   \until }
 */
#define EMERGENCY_NOTIFICATION_GET_PROPERTY AJ_APP_MESSAGE_ID(0 + NUM_PRE_NOTIFICATION_PRODUCER_OBJECTS, 0, AJ_PROP_GET)

/*!
   \brief Get Property event for Warning NotificationService object
   \details
   \dontinclude ProducerSample.c
   \skip switch (msg->msgId)
   \until }
 */
#define WARNING_NOTIFICATION_GET_PROPERTY   AJ_APP_MESSAGE_ID(1 + NUM_PRE_NOTIFICATION_PRODUCER_OBJECTS, 0, AJ_PROP_GET)

/*!
   \brief Get Property event for Info NotificationService object
   \details
   \dontinclude ProducerSample.c
   \skip switch (msg->msgId)
   \until }
 */
#define INFO_NOTIFICATION_GET_PROPERTY      AJ_APP_MESSAGE_ID(2 + NUM_PRE_NOTIFICATION_PRODUCER_OBJECTS, 0, AJ_PROP_GET)

/*!
   \brief Set Property event for Emergency NotificationService object
   \details
   \dontinclude ProducerSample.c
   \skip switch (msg->msgId)
   \until }
 */
#define EMERGENCY_NOTIFICATION_SET_PROPERTY AJ_APP_MESSAGE_ID(0 + NUM_PRE_NOTIFICATION_PRODUCER_OBJECTS, 0, AJ_PROP_SET)

/*!
   \brief Set Property event for Warning NotificationService object
   \details
   \dontinclude ProducerSample.c
   \skip switch (msg->msgId)
   \until }
 */
#define WARNING_NOTIFICATION_SET_PROPERTY   AJ_APP_MESSAGE_ID(1 + NUM_PRE_NOTIFICATION_PRODUCER_OBJECTS, 0, AJ_PROP_SET)

/*!
   \brief Set Property event for Info NotificationService object
   \details
   \dontinclude ProducerSample.c
   \skip switch (msg->msgId)
   \until }
 */
#define INFO_NOTIFICATION_SET_PROPERTY      AJ_APP_MESSAGE_ID(2 + NUM_PRE_NOTIFICATION_PRODUCER_OBJECTS, 0, AJ_PROP_SET)

/*!
   \brief Get Version event for Emergency NotificationService object
   \details
   \dontinclude ProducerSample.c
   \skip switch (msg->msgId)
   \until }
 */
#define GET_EMERGENCY_NOTIFICATION_VERSION_PROPERTY AJ_APP_PROPERTY_ID(0 + NUM_PRE_NOTIFICATION_PRODUCER_OBJECTS, 1, 1)

/*!
   \brief Get Version event for Warning NotificationService object
   \details
   \dontinclude ProducerSample.c
   \skip switch (msg->msgId)
   \until }
 */
#define GET_WARNING_NOTIFICATION_VERSION_PROPERTY   AJ_APP_PROPERTY_ID(1 + NUM_PRE_NOTIFICATION_PRODUCER_OBJECTS, 1, 1)

/*!
   \brief Get Version event for Info NotificationService object
   \details
   \dontinclude ProducerSample.c
   \skip switch (msg->msgId)
   \until }
 */
#define GET_INFO_NOTIFICATION_VERSION_PROPERTY      AJ_APP_PROPERTY_ID(2 + NUM_PRE_NOTIFICATION_PRODUCER_OBJECTS, 1, 1)

/*!
   \brief Length of the AppID field
 */
#define UUID_LENGTH 16

/*!
   \brief The object path on which "Emergency" type notifications are sent
 */
extern const char ServicePathEmergency[];

/*!
   \brief The object path on which "warning" type notifications are sent
 */
extern const char ServicePathWarning[];

/*!
   \brief The object path on which "Info" type notifications are sent
 */
extern const char ServicePathInfo[];

/*!
   \brief AllJoyn interface for the NotificationService
 */
extern const AJ_InterfaceDescription NSInterfaces[];

/*!
   \brief AllJoyn objects exposed by the NotificationProducer
 */
#define NOTIFICATION_PRODUCER_APPOBJECTS \
    { ServicePathEmergency,  NSInterfaces }, \
    { ServicePathWarning,    NSInterfaces }, \
    { ServicePathInfo,       NSInterfaces },

/*!
   \brief AllJoyn objects announced by the NotificationProducer
 */
#define NOTIFICATION_ANNOUNCEOBJECTS  \
    { ServicePathEmergency,  NSInterfaces }, \
    { ServicePathWarning,    NSInterfaces }, \
    { ServicePathInfo,       NSInterfaces },


/*!
   \brief struct that holds the notification content
 */
typedef struct {
    uint16_t messageType;                       /**< messageType One of \ref INFO, \ref WARNING, or \ref EMERGENCY */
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
} producer_notificaiton;

/*!
   \brief Prepare a notification for sending. Call \ref SendNotifications to actually send the notification after calling this function
   \param notificaitonContent The content of the notification to be set
   \return AJ_Status
 */
extern AJ_Status SetNotification(producer_notificaiton*notificaitonContent);

/*!
   \brief Send the notifications previously set with \ref SetNotification
   \return AJ_Status
 */
extern AJ_Status SendNotifications();

/*!
   \brief Instruct the AllJoyn bus to remove last message of the specified message type from the bus
   \details
   Effectively, this overrides the ttl parameter in the \ref SetNotification function
   \param messageType One of \ref INFO, \ref WARNING, or \ref EMERGENCY
   \return AJ_Status
 */
extern AJ_Status DeleteLastMsg(uint16_t messageType);

/*!
   \brief Implementation of GetProperty functionality for the notification objects
   \details
   Use this function to respond to Get Property events as a callback function passed to AJ_BusPropGet
   \dontinclude ProducerSample.c
   \skip switch (msg->msgId)
   \until }
   \param replyMsg The reply message that will be sent
   \param propId The identifier of the property field
   \param context For internal use
   \return AJ_Status
 */
extern AJ_Status GetNotificationProperty(AJ_Message* replyMsg, uint32_t propId, void* context);

/*!
   \brief Implementation of SetProperty functionality for the notification objects
   \details
   Use this function to respond to Set Property events as a callback function passed to AJ_BusPropSet
   \dontinclude ProducerSample.c
   \skip switch (msg->msgId)
   \until }
   \param replyMsg The reply message that will be sent
   \param propId The identifier of the property field
   \param context For internal use
   \return AJ_Status
 */
extern AJ_Status SetNotificationProperty(AJ_Message* replyMsg, uint32_t propId, void* context);

/*
 * Functions to be implemented by Application
 */

/**
 * Initialize the Notification Service
 */
void Producer_Init();

/**
 * Start the Producer Service
 */
AJ_Status Producer_StartService(AJ_BusAttachment* bus, const char* busAddress, uint32_t timeout, uint8_t connected);

/**
 * Function called after service connects
 * @param bus
 */
void Producer_ConnectedHandler(AJ_BusAttachment* bus);

/**
 * If idle, do work
 * @param bus
 */
void Producer_DoWork(AJ_BusAttachment* bus);

/**
 * MessageProcessor function for the producer
 * @param bus
 * @param msg
 * @param msgStatus
 * @return status - was message handled
 */
Service_Status Producer_MessageProcessor(AJ_BusAttachment* bus, AJ_Message* msg, AJ_Status*msgStatus);

/**
 * Finish Producer - called when bus disconnects
 * @param bus
 */
void Producer_Finish(AJ_BusAttachment* bus);

#endif /* NOTIFICATIONPRODUCER_H_ */
