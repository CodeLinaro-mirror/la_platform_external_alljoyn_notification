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

#include "Transport.h"
#include "NotificationServiceImpl.h"
#include "NotificationConstants.h"
#include "PayloadAdapter.h"

using namespace ajn;
using namespace nsConsts;
using namespace std;

Transport* Transport::s_Instance(0);

Transport::Transport() : m_Bus(0), m_Receiver(0), m_Consumer(0), m_SuperAgent(0), m_AnnounceReceiver(0),  m_AnnounceSender(0),
    m_IsRemoteBusAttachment(false), m_IsSendingDisabled(false),
    m_IsReceivingDisabled(false), m_IsSuperAgentDisabled(false),
    m_IsListeningToSuperAgent(false), TAG(TAG_TRANSPORT)
{
    for (int indx = 0; indx < MESSAGE_TYPE_CNT; indx++)
        m_Producers[indx] = 0;
}

Transport::~Transport()
{
    if (m_Bus)
        cleanup();
}

Transport* Transport::getInstance()
{
    if (!s_Instance)
        s_Instance = new Transport();
    return s_Instance;
}

bool Transport::createBusAttachment(std::string busAddress)
{
    GenericLogger* logger = NotificationServiceImpl::getInstance()->getLogger();
    if (m_Bus) {
        if (logger)
            logger->warn(TAG, "Could not create this BusAttachment, bus attachment already exists");
        return false;
    }

    m_Bus = new BusAttachment(BUS_NAME.c_str(), true);

    /* Start the BusAttachment */
    QStatus status = m_Bus->Start();
    if (status != ER_OK) {
        if (logger)
            logger->warn(TAG, "Could not start BusAttachment. Status: " + string(QCC_StatusText(status)));
        return false;
    }

    /* Connect to the daemon using address provided*/
    if (busAddress.empty())
        status = m_Bus->Connect();
    else
        status = m_Bus->Connect(busAddress.c_str());

    if (status != ER_OK) {
        if (logger)
            logger->warn(TAG, "Could not connect BusAttachment. Status: " + string(QCC_StatusText(status)));
        return false;
    }

    return true;
}

bool Transport::setBusAttachment(ajn::BusAttachment* bus)
{
    GenericLogger* logger = NotificationServiceImpl::getInstance()->getLogger();
    if (m_Bus) {
        if (logger)
            logger->warn(TAG, "Could not accept this BusAttachment, bus attachment already exists");
        return false;
    }

    if (!bus->IsStarted() || !bus->IsConnected()) {
        if (logger)
            logger->warn(TAG, "Could not acccept this BusAttachment, bus attachment not started or not connected");
        return false;
    }

    m_Bus = bus;
    m_IsRemoteBusAttachment = true;
    return true;
}

bool Transport::disableSuperAgent()
{
    if (m_Consumer || m_SuperAgent)
        return false;         // Receiver already started
    m_IsSuperAgentDisabled = true;
    return true;
}

void Transport::setNotificationReceiver(NotificationReceiver* notificationReceiver)
{
    m_Receiver = notificationReceiver;
}

void Transport::onReceivedNotification(Notification const& notification)
{
    GenericLogger* logger = NotificationServiceImpl::getInstance()->getLogger();

    if (m_Receiver == 0) { // should not happen
        if (logger)
            logger->warn(TAG, "Could not receive message, Receiver is not initialized");
        return;
    }

    if (m_IsReceivingDisabled) {
        if (logger)
            logger->info(TAG, "Could not receive message, Receiving is Disabled");
        return;
    }
    m_Bus->EnableConcurrentCallbacks();

    m_Receiver->receive(notification);
}

bool Transport::sendNotification(NotificationMessageType messageType,
                                 MsgArg const notificationArgs[AJ_NOTIFY_NUM_PARAMS], unsigned short int ttl)
{
    GenericLogger* logger = NotificationServiceImpl::getInstance()->getLogger();

    if (m_Producers[messageType] == 0) {
        if (logger)
            logger->warn(TAG, "Could not send message, Sender is not initialized");
        return false;
    }

    if (m_IsSendingDisabled) {
        logger->info(TAG, "Could not send message, Sending is Disabled");
        return false;
    }

    return m_Producers[messageType]->sendSignal(notificationArgs, ttl);
}


bool Transport::deleteLastMsg(NotificationMessageType messageType)
{
    GenericLogger* logger = NotificationServiceImpl::getInstance()->getLogger();

    if (m_Producers[messageType] == 0) {
        if (logger)
            logger->warn(TAG, "Could not delete message, Sender is not initialized");
        return false;
    }

    return m_Producers[messageType]->deleteLastMsg(messageType);
}

/*
   RichNotificationContent* Transport::getRichContent(string const &url, RichNotificationType const& mediaType)
   {
        map<string, RichNotificationContent*>::iterator iterator;
        iterator = m_RichNotificationContents.find(url);

        if (iterator == m_RichNotificationContents.end())
            return 0;

        if (iterator->second->getMediaType() != mediaType)
                return 0;

        return iterator->second;
   }

   RichNotificationContentIcon* Transport::createRichContentIcon(string const& url)
   {
        GenericLogger* logger = NotificationServiceImpl::getInstance()->getLogger();

        RichNotificationContent* richNotContent = getRichContent(url, ICON);
        if (richNotContent)
                return static_cast<RichNotificationContentIcon*>(richNotContent);

        //The object does not yet exist, so create it
        RichNotificationContentIcon* richNotificationContent = new RichNotificationContentIcon(url);

        QStatus status;
        status = richNotificationContent->getBusObject()->start(m_Bus);
        if (status != ER_OK)
        {
        if (logger)
                    logger->warn(TAG, "Could not start BusObject. Status: " + string(QCC_StatusText(status)));
        return 0;
        }

        status = m_Bus->RegisterBusObject(*(richNotificationContent->getBusObject()));
        if (status != ER_OK)
        {
            if (logger)
                logger->warn(TAG, "Could not register rich content BusObject. Status: " + string(QCC_StatusText(status)));
                return 0;
        }

        m_RichNotificationContents[url] = richNotificationContent;

        return richNotificationContent;
   }

   RichNotificationContentAudio* Transport::createRichContentAudio(string const& url, bool replacesText)
   {
        GenericLogger* logger = NotificationServiceImpl::getInstance()->getLogger();

        RichNotificationContent* richNotContent = getRichContent(url, AUDIO);
        if (richNotContent)
                return static_cast<RichNotificationContentAudio*>(richNotContent);

        //The object does not yet exist, so create it
        RichNotificationContentAudio* richNotificationContent = new RichNotificationContentAudio(url, replacesText);
        QStatus status;
        status = richNotificationContent->getBusObject()->start(m_Bus);
        if (status != ER_OK)
        {
        if (logger)
                    logger->warn(TAG, "Could not start BusObject. Status: " + string(QCC_StatusText(status)));
        return 0;
        }

        status = m_Bus->RegisterBusObject(*(richNotificationContent->getBusObject()));
        if (status != ER_OK)
        {
            if (logger)
                logger->warn(TAG, "Could not register rich content BusObject. Status: " + string(QCC_StatusText(status)));
                return 0;
        }
        m_RichNotificationContents[url] = richNotificationContent;
    return richNotificationContent;
   }

   SessionOpts Transport::getSessionOpts()
   {
    SessionOpts sessionOpts;
    sessionOpts.traffic = SessionOpts::TRAFFIC_MESSAGES;
    sessionOpts.isMultipoint = false;
    sessionOpts.proximity = SessionOpts::PROXIMITY_ANY;
    const TransportMask SERVICE_TRANSPORT_TYPE = TRANSPORT_ANY;
    sessionOpts.transports = SERVICE_TRANSPORT_TYPE;
    return sessionOpts;
   }
 */

bool Transport::startSenderTransport(bool startSuperAgent)
{
    GenericLogger* logger = NotificationServiceImpl::getInstance()->getLogger();

    if (m_Producers[0]) {
        if (logger)
            logger->info(TAG, "Sender Transport already started. Ignoring request");
        return true;
    }

    if (!m_Bus)
        if (!createBusAttachment(""))
            return false;

/*    bool unbindSessionPort = false;
    if (!m_SessionPortListener)
    {
        if (logger)
                logger->info(TAG, "Binding port to receive sessions.");

        m_SessionPortListener = new TransportSessionPortListener();
        const SessionOpts sessionOpts = getSessionOpts();
        SessionPort sessionPort = RICHCONTENT_PORT_NUMBER;
        QStatus status = m_Bus->BindSessionPort(sessionPort, sessionOpts, *m_SessionPortListener);
        if (status != ER_OK)
        {
                if (logger)
                        logger->warn(TAG, "Could not bind session to port. "  + string(QCC_StatusText(status)));
                cleanupTransportProducer(-1);
        }
    }

    unbindSessionPort = true;
 */
    for (int messageTypeIndx = 0; messageTypeIndx < MESSAGE_TYPE_CNT; messageTypeIndx++) {
        QStatus status = ER_OK;
        if (startSuperAgent) {
            m_Producers[messageTypeIndx] = new NotificationTransportProducer(m_Bus,
                                                                             AJ_PRODUCER_SERVICE_PATH_PREFIX + MessageTypeUtil::getMessageTypeString(messageTypeIndx),
                                                                             status, AJ_SA_INTERFACE_NAME);

        } else {
            m_Producers[messageTypeIndx] = new NotificationTransportProducer(m_Bus,
                                                                             AJ_PRODUCER_SERVICE_PATH_PREFIX + MessageTypeUtil::getMessageTypeString(messageTypeIndx), status);
        }

        if (status != ER_OK) {
            if (logger)
                logger->warn(TAG, "Could not create BusObject. Status: " + string(QCC_StatusText(status)));
            cleanupTransportProducer(messageTypeIndx);
            return false;
        }

        status = m_Bus->RegisterBusObject(*m_Producers[messageTypeIndx]);
        if (status != ER_OK) {
            if (logger)
                logger->warn(TAG, "Could not register BusObject. Status: " + string(QCC_StatusText(status)));
            cleanupTransportProducer(messageTypeIndx);
            return false;
        }
    }
    if (startSuperAgent) {
        sendAnnouncement(TTL_MAX);
    }

    if (logger)
        logger->info(TAG, "Started Sender successfully");

    return true;
}

bool Transport::listenForAnnouncements()
{
    GenericLogger* logger = NotificationServiceImpl::getInstance()->getLogger();
    bool registeredBus = false;
    do {
        QStatus status = ER_OK;
        m_AnnounceReceiver = new NotificationAnnounce(m_Bus, AJ_ANNOUNCE_SERVICE_PATH, status);

        if (status != ER_OK) {
            if (logger)
                logger->warn(TAG, "Could not create Announcement BusObject. Status: " + string(QCC_StatusText(status)));
            break;
        }

        status = m_Bus->RegisterBusObject(*m_AnnounceReceiver);
        if (status != ER_OK) {
            if (logger)
                logger->warn(TAG, "Could not register Announcement BusObject. Status: " + string(QCC_StatusText(status)));
            break;
        }

        registeredBus = true;

        string AJ_ANNOUNCE_INTERFACE_MATCH = AJ_SESSIONLESS_MATCH + ",interface='" + AJ_ANNOUNCE_INTERFACE_NAME + "'";
        status = m_Bus->AddMatch(AJ_ANNOUNCE_INTERFACE_MATCH.c_str());
        if (status != ER_OK) {
            if (logger)
                logger->warn(TAG, "Could not add announcement match. Status: " + string(QCC_StatusText(status)));
            break;
        }

        if (logger)
            logger->info(TAG, "Started Announcer successfully");

        return true;
    } while (0);

    cleanupAnnouncementReceiver(registeredBus);
    return false;
}

bool Transport::startReceiverTransport()
{
    GenericLogger* logger = NotificationServiceImpl::getInstance()->getLogger();
    if (m_Consumer || m_SuperAgent) {
        if (logger)
            logger->info(TAG, "Receiver Transport already started. Ignoring request");
        return true;
    }

    if (!m_Bus)
        if (!createBusAttachment(""))
            return false;

    bool consumerRegisteredBus   = false;
    bool superagentRegisteredBus = false;

    do {
        QStatus status = ER_OK;

        m_Consumer = new NotificationTransportConsumer(m_Bus, AJ_CONSUMER_SERVICE_PATH, status);

        if (status != ER_OK) {
            if (logger)
                logger->warn(TAG, "Could not create Consumer BusObject. Status: " + string(QCC_StatusText(status)));
            break;
        }

        status = m_Bus->RegisterBusObject(*m_Consumer);
        if (status != ER_OK) {
            if (logger)
                logger->warn(TAG, "Could not register Consumer BusObject. Status: " + string(QCC_StatusText(status)));
            break;
        }

        consumerRegisteredBus = true;

        string AJ_NOTIFICATION_INTERFACE_MATCH = AJ_SESSIONLESS_MATCH + ",interface='" + AJ_NOTIFICATION_INTERFACE_NAME + "'";

        if (logger)
            logger->debug(TAG, "Match string is: " + AJ_NOTIFICATION_INTERFACE_MATCH);

        status = m_Bus->AddMatch(AJ_NOTIFICATION_INTERFACE_MATCH.c_str());

        if (status != ER_OK) {
            if (logger)
                logger->warn(TAG, "Could not add filter match for notification service. Status: " + string(QCC_StatusText(status)));
            break;
        }

        if (!m_IsSuperAgentDisabled) {
            m_SuperAgent = new NotificationTransportSuperAgent(m_Bus, AJ_CONSUMER_SERVICE_PATH, status);

            if (status != ER_OK) {
                if (logger)
                    logger->warn(TAG, "Could not create SuperAgent BusObject. Status: " + string(QCC_StatusText(status)));
                break;
            }

            status = m_Bus->RegisterBusObject(*m_SuperAgent);
            if (status != ER_OK) {
                if (logger)
                    logger->warn(TAG, "Could not register SuperAgent BusObject. Status: " + string(QCC_StatusText(status)));
                break;
            }
            superagentRegisteredBus = true;

            string AJ_SUPERAGENT_INTERFACE_MATCH = AJ_SESSIONLESS_MATCH + ",interface='" + AJ_SA_INTERFACE_NAME + "'";

            if (logger)
                logger->debug(TAG, "SuperAgent Match string is: " + AJ_SUPERAGENT_INTERFACE_MATCH);

            status = m_Bus->AddMatch(AJ_SUPERAGENT_INTERFACE_MATCH.c_str());
            if (status != ER_OK) {
                if (logger)
                    logger->warn(TAG, "Could not add filter match. Status: " + string(QCC_StatusText(status)));
                break;
            }

            if (!listenForAnnouncements()) {
                if (logger)
                    logger->warn(TAG, "Could not listen for announcements.");
                break;
            }
        }

        if (logger)
            logger->info(TAG, "Started Receiver successfully");
        return true;
    } while (0);

    if (logger)
        logger->info(TAG, "Not listening to any producers");

    cleanupTransportConsumer(consumerRegisteredBus);
    if (!m_IsSuperAgentDisabled)
        cleanupTransportSuperAgent(superagentRegisteredBus);
    return false;
}

bool Transport::sendAnnouncement(unsigned short int ttl)
{
    GenericLogger* logger = NotificationServiceImpl::getInstance()->getLogger();

    if (m_AnnounceSender) {
        if (logger)
            logger->info(TAG, "AnnouncementSender already initialized");
        return true;
    }
    QStatus status = ER_OK;

    m_AnnounceSender = new NotificationAnnounce(m_Bus, AJ_ANNOUNCE_SERVICE_PATH, status, false);

    if (status != ER_OK) {
        if (logger)
            logger->warn(TAG, "Could not create Announcement BusObject. Status: " + string(QCC_StatusText(status)));
        return false;
    }
    status = m_Bus->RegisterBusObject(*m_AnnounceSender);

    if (status != ER_OK) {
        if (logger)
            logger->warn(TAG, "Could not register Annnounce BusObject. Status: " + string(QCC_StatusText(status)));
        cleanupAnnouncementSender();
        return false;
    }

    MsgArg announceArgs[AJ_ANNOUNCE_NUM_PARAMS];
    MsgArg serviceMetaDataArg;
    MsgArg objectDescArg;
    const char* interfacesNames[1];

    size_t metaDataSize = AJ_NUM_METADATA_DEFLT_PARAMS;
    MsgArg metaData[metaDataSize];
    MsgArg objectDescArrayArg[1];

    do {
        if ((status = announceArgs[0].Set(AJPARAM_U_INT.c_str(), NotificationService::PROTO_VERSION)))
            break;

        if ((status = announceArgs[1].Set(AJPARAM_U_INT.c_str(), ANNOUNCMENT_PORT_NUMBER)))
            break;

        interfacesNames[0] = AJ_SA_INTERFACE_NAME.c_str();

        status = objectDescArrayArg[0].Set(AJPARAM_STRUCT_STR_ARR_STR.c_str(), AJ_ANNOUNCE_SERVICE_PATH.c_str(), 1, interfacesNames);

        if ((status = announceArgs[2].Set(AJPARAM_ARR_STRUCT_STR_ARR_STR.c_str(), 1, objectDescArrayArg)))
            break;


        /* Currently metaData is empty */
        if ((status = announceArgs[3].Set(AJPARAM_ARR_DICT_STR_VAR.c_str(), metaDataSize, metaData)))
            break;

        break;
    } while (0);

    if (status != ER_OK) {
        if (logger)
            logger->warn(TAG, "Could not register send Announce. Status: " + string(QCC_StatusText(status)));
        cleanupAnnouncementSender();
        return false;
    }

    return m_AnnounceSender->sendAnnounce(announceArgs, TTL_MAX);
}


bool Transport::listenToSuperAgent(const char* senderId)
{
    GenericLogger* logger = NotificationServiceImpl::getInstance()->getLogger();

    do {
        m_SuperAgent->setIsFirstSuperAgent(false);
        m_Bus->EnableConcurrentCallbacks();
        QStatus status = ER_OK;
        string AJ_REMOVE_MATCH = AJ_SESSIONLESS_MATCH + ",interface='" + AJ_NOTIFICATION_INTERFACE_NAME + "'";
        string AJ_SA_REMOVE_MATCH = AJ_SESSIONLESS_MATCH + ",interface='" + AJ_SA_INTERFACE_NAME + "'";
        string AJ_ANNOUNCE_REMOVE_MATCH = AJ_SESSIONLESS_MATCH + ",interface='" + AJ_ANNOUNCE_INTERFACE_NAME + "'";

        status = m_Bus->RemoveMatch(AJ_REMOVE_MATCH.c_str());
        if (status != ER_OK) {
            if (logger)
                logger->warn(TAG, "Could not remove regular match from bus. Status: " + string(QCC_StatusText(status)));
            break;
        }
        cleanupTransportConsumer(true);

        status = m_Bus->RemoveMatch(AJ_ANNOUNCE_REMOVE_MATCH.c_str());
        if (status != ER_OK) {
            if (logger)
                logger->warn(TAG, "Could not remove announce match from bus. Status: " + string(QCC_StatusText(status)));
            break;
        }
        cleanupAnnouncementReceiver(true);

        string AJ_SA_ADD_MATCH = AJ_SESSIONLESS_MATCH + ",sender='" + string(senderId) + "'";

        if (logger)
            logger->debug(TAG, "SuperAgent add match:" + AJ_SA_ADD_MATCH);

        status = m_Bus->AddMatch(AJ_SA_ADD_MATCH.c_str());
        if (status != ER_OK) {
            if (logger)
                logger->warn(TAG, "Could not add Super Agent filter match. Status: " + string(QCC_StatusText(status)));
            break;
        }

        status = m_Bus->RemoveMatch(AJ_SA_REMOVE_MATCH.c_str());
        if (status != ER_OK) {
            if (logger)
                logger->warn(TAG, "Could not remove super agent match from bus. Status: " + string(QCC_StatusText(status)));
            break;
        }

        m_IsListeningToSuperAgent = true;

        if (logger)
            logger->info(TAG, "Added Super Agent successfully");
        return true;
    } while (0);

    return false;
}

/*
   void Transport::cleanupRichContent()
   {
        map<string, RichNotificationContent*>::iterator rich_it =  m_RichNotificationContents.begin();

        while (rich_it != m_RichNotificationContents.end())
        {
                m_Bus->UnregisterBusObject(*(rich_it->second->getBusObject()));
                delete rich_it->second;
                m_RichNotificationContents.erase(rich_it++);
        }

   }
 */

void Transport::cleanupTransportProducer(int messageTypeIndx, bool unbindSessionPort, bool unregister)
{
    while (messageTypeIndx >= 0) {
        if (unregister)
            m_Bus->UnregisterBusObject(*m_Producers[messageTypeIndx]);
        delete m_Producers[messageTypeIndx];
        m_Producers[messageTypeIndx] = 0;
        messageTypeIndx--;
    }
/*
    if (unbindSessionPort)
    {
        m_Bus->UnbindSessionPort(RICHCONTENT_PORT_NUMBER);
    }
    delete m_SessionPortListener;
    m_SessionPortListener = 0;
 */
}

void Transport::cleanupTransportProducer()
{
    if (m_Producers[0] != 0)
        cleanupTransportProducer(MESSAGE_TYPE_CNT - 1, false, true);
}

void Transport::cleanupTransportConsumer(bool unregister)
{
    if (unregister) {
        m_Consumer->unregisterHandler(m_Bus);
        m_Bus->UnregisterBusObject(*m_Consumer);
    }
    delete m_Consumer;
    m_Consumer = 0;
}


void Transport::cleanupTransportSuperAgent(bool unregister)
{
    if (unregister) {
        m_SuperAgent->unregisterHandler(m_Bus);
        m_Bus->UnregisterBusObject(*m_SuperAgent);
    }
    delete m_SuperAgent;
    m_SuperAgent = 0;
}


void Transport::cleanupAnnouncementReceiver(bool unregister)
{
    if (unregister) {
        m_AnnounceReceiver->unregisterHandler(m_Bus);
        m_Bus->UnregisterBusObject(*m_AnnounceReceiver);
    }
    delete m_AnnounceReceiver;
    m_AnnounceReceiver = 0;
}


void Transport::cleanupAnnouncementSender(bool unregister)
{
    if (unregister) {
        m_AnnounceSender->unregisterHandler(m_Bus);
        m_Bus->UnregisterBusObject(*m_AnnounceSender);
    }
    delete m_AnnounceSender;
    m_AnnounceSender = 0;
}

void Transport::cleanup()
{
    if (m_Bus == 0)
        return;

    if (m_Producers[0] != 0)
        cleanupTransportProducer(MESSAGE_TYPE_CNT - 1, true, true);
    if (m_Consumer != 0)
        cleanupTransportConsumer(true);
    if (m_SuperAgent != 0)
        cleanupTransportSuperAgent(true);
    if (m_AnnounceReceiver != 0)
        cleanupAnnouncementReceiver(true);
    if (m_AnnounceSender != 0)
        cleanupAnnouncementSender(true);

/*
    if (!m_IsRemoteBusAttachment)
    {
        m_Bus->UnbindSessionPort(RICHCONTENT_PORT_NUMBER);
        m_Bus->Stop();
        m_Bus->Join();
        delete m_Bus;
    }
 */
    m_Bus = 0;

    s_Instance = 0;
    delete this;
}

ajn::BusAttachment* Transport::getBusAttachment()
{
    return m_Bus;
}


