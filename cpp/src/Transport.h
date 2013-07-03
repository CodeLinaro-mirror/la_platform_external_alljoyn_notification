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

#ifndef TRANSPORT_H_
#define TRANSPORT_H_

#include <iostream>
#include <map>
#include <list>
#include "alljoyn/BusAttachment.h"
#include <alljoyn/notification/NotificationReceiver.h>
#include <alljoyn/notification/NotificationEnums.h>
#include "NotificationConstants.h"
#include "NotificationTransportProducer.h"
#include "NotificationTransportConsumer.h"
#include "NotificationTransportSuperAgent.h"
#include "NotificationAnnounce.h"
//#include "TransportSessionPortListener.h"
#include "NotificationConstants.h"

class Transport {
  public:
    /**
     * Destructor of Transport
     */
    ~Transport();

/**
 * static function to get an Instance of the Transport class
 * @return pointer to Transport instance
 */
    static Transport* getInstance();

    /**
     * Sets the internal busAttachment to the one
     * provided in the parameter
     * @param bus
     * @return success/failure
     */
    bool setBusAttachment(ajn::BusAttachment* bus);

    /**
     * CreateBusAttachment receives a BusAddress
     * It creates a new bus, starts it and tries
     * to connect it to the address received in the param
     * If address is an empty string tries to connect to a local daemon
     * Returns true if it succeeds, false if it fails
     * @param busAddress
     * @return success/fail
     */
    bool createBusAttachment(std::string busAddress);

    /**
     * Disabling superagent mode. Needs to be called before
     * starting receiver
     */
    bool disableSuperAgent();

    /**
     * Sets the internal NotificationReceiver to the one
     * provided in the parameter
     * @param notificationReceiver
     */
    void setNotificationReceiver(NotificationReceiver* notificationReceiver);

    /**
     * Start the Sender Transport:
     * Create a BusAttachment if one doesn't exist.
     * Create the NotificationTransportProducers (one per MessageType)
     * @return success/failure
     */
    bool startSenderTransport(bool startSuperAgent = false);

    /**
     * Start the Receiver Transport:
     * Create a BusAttachment if one doesn't exist.
     * create the NotificationTransportConsumer to handle the signals
     * @return success/fail
     */
    bool startReceiverTransport();

    /**
     * SuperAgent sends announcment
     * @param ttl
     * @return success/failure
     */
    bool sendAnnouncement(unsigned short int ttl);

    /**
     * Begin listening to found SuperAgent
     * @param senderId
     * @return success/failure
     */

    bool listenToSuperAgent(const char* senderId);

    /**
     * Send Notification
     * @param messageType
     * @param protoArg
     * @param notificationIdArg
     * @param attributesArg
     * @param notificationTextArg
     * @param ttl
     * @return success/failure
     */
    bool sendNotification(NotificationMessageType messageType,
                          ajn::MsgArg const notificationArgs[nsConsts::AJ_NOTIFY_NUM_PARAMS],
                          unsigned short int ttl);

    /**
     * Delete the last Signal sent off the bus by sending a signal with TTL of 1
     * @param messageType   - the messageType of the signal to be deleted
     * @param protoArg      - empty pototype MsgArg
     * @param notificationIdArg      - empty notificationId MsgArg
     * @param attributesArg - empty attributes MsgArg
     * @param notificationTextArg - empty notification Msgarg
     * @return success/failure
     */
    bool deleteLastMsg(NotificationMessageType messageType);

    /**
     * Pass on the notification received to the NotificationReceiver
     * @param notification
     */
    void onReceivedNotification(Notification const& notification);

    /**
     * Called on shutdown. Cleans up Alljoyn objects and frees memory where necessary
     */
    void cleanup();

    /**
     * Cleanup the TransportConsumer objects. Also Unregisteres the BusObject depending on input param
     * @param unregister - should BusObject be Unregistered from Bus
     */
    void cleanupTransportConsumer(bool unregister = false);

    /**
     * Cleanup the TransportSuperAgent object. Also Unregisteres the BusObject depending on input param
     * @param unregister - should BusObject be Unregistered from Bus
     */
    void cleanupTransportSuperAgent(bool unregister = false);


    /**
     * Cleanup all TransportProducer objects. and Unregister the BusObject
     */
    void cleanupTransportProducer();

    /**
     * Cleanup all AnnouncementReceiver objects. and Unregister the BusObject
     */
    void cleanupAnnouncementReceiver(bool unregister = false);

    /**
     * Cleanup all AnnouncementSender objects. and Unregister the BusObject
     */
    void cleanupAnnouncementSender(bool unregister = false);

    /**
     * getBusAttachment - returns BusObject
     */
    ajn::BusAttachment* getBusAttachment();

  private:

    /**
     * Private Constructor - singleton Class
     */
    Transport();

    /**
     * Cleanup the TransportProducer objects. Start from messageTypeIndx param and work backwards
     * Also Unregisters the BusObject depending on input param
     * @param messageTypeIndx - messageTypeIndx to start from
     * @param unbindSessionPort - shoud the sessionPortListener be unbound
     * @param unregister - should BusObject be Unregistered from Bus
     */

    void cleanupTransportProducer(int messageTypeIndx, bool unbindSessionPort = false,  bool unregister = false);

    /*
     * getSessionOpts for sessionPortListener
     */
    //ajn::SessionOpts getSessionOpts();

    /**
     * listenForSuperAgent uses AllJoyn's announcement interface to try and find a SuperAgent
     * Messages are sessionless
     */
    bool listenForAnnouncements();


    /**
     * Static instance of Transport. Makes Transport a singleton
     */
    static Transport* s_Instance;

    /**
     * Alljoyn BusAttachment that will be used to connect to Bus
     */
    ajn::BusAttachment* m_Bus;

    /**
     * NotificationReceiver that will receive the incoming notifications
     * Must be created external from library and passed in
     */
    NotificationReceiver* m_Receiver;

    /**
     * The BusObjects for the Producer. One per MessageType
     */
    NotificationTransportProducer* m_Producers[MESSAGE_TYPE_CNT];

    /**
     * The BusObjects for the Consumer.
     */
    NotificationTransportConsumer* m_Consumer;

    /**
     * The BusObjects for the SuperAgent.
     */
    NotificationTransportSuperAgent* m_SuperAgent;

    /**
     * SessionPort Listener - Binds the transport to a specific port to accept session requests
     */
    //TransportSessionPortListener* m_SessionPortListener;

    /**
     * The BusObjects for the used to search for super agents Announcements.
     */
    NotificationAnnounce* m_AnnounceReceiver;

    /**
     * The BusObjects for the Announcements.
     */
    NotificationAnnounce* m_AnnounceSender;

    /**
     * Did the BusAttachment get passed in or did we create it
     * Used to check if we should destroy it on cleanup
     */
    bool m_IsRemoteBusAttachment;

    /**
     * Boolean to dictate whether we send notifications or swallow them
     */
    bool m_IsSendingDisabled;

    /**
     * Boolean to dictate whether we receive notifications or swallow them
     */
    bool m_IsReceivingDisabled;

    /**
     * Boolean to dictate whether Super Agent functionality is enabled or not
     */
    bool m_IsSuperAgentDisabled;

    /**
     * Boolean to indicate whether a Super Agent was found and being listened to
     */
    bool m_IsListeningToSuperAgent;

    /**
     * Tag for logging
     */
    std::string TAG;


};

#endif /* TRANSPORT_H_ */
