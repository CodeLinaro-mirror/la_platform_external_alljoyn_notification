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

#include "NotificationAnnounce.h"
#include "NotificationConstants.h"
#include "PayloadAdapter.h"
#include "NotificationServiceImpl.h"
#include "Transport.h"

using namespace ajn;
using namespace std;
using namespace nsConsts;

NotificationAnnounce::NotificationAnnounce(
    BusAttachment* bus, string const& servicePath, QStatus& status, bool registerSignalHandler) :
    NotificationTransport(bus, servicePath, status, AJ_ANNOUNCE_INTERFACE_NAME, TAG_NOTIFICATION_ANNOUNCE)
{
    if (status != ER_OK)
        return;

    GenericLogger* logger = NotificationServiceImpl::getInstance()->getLogger();

    if (logger)
        logger->info(TAG, "Creating NotificationAnnounce bus object.");

    if (registerSignalHandler) {
        // register the signal handler
        status =  bus->RegisterSignalHandler(this,
                                             static_cast<MessageReceiver::SignalHandler>(&NotificationAnnounce::handleSignal),
                                             m_SignalMethod,
                                             NULL);

        if (logger) {
            if (status != ER_OK)
                logger->warn(TAG, "Could not register the SignalHandler");
            else
                logger->debug(TAG, "Registered the SignalHandler successfully");
        }
    }
}
void NotificationAnnounce::handleSignal(const InterfaceDescription::Member* member, const char* srcPath, Message& msg)
{
    GenericLogger* logger = NotificationServiceImpl::getInstance()->getLogger();

    if (logger)
        logger->warn(TAG, "Received announcement signal");


    if (PayloadAdapter::checkAnnounceForSuperAgent(msg)) {
        const char* announcementSender = msg->GetSender();
        Transport* transport = Transport::getInstance();

        if (!transport->listenToSuperAgent(announcementSender)) {
            if (logger)
                logger->warn(TAG, "Could not listen to SuperAgent");
            return;
        }
    }
}

void NotificationAnnounce::unregisterHandler(BusAttachment* bus)
{
    bus->UnregisterSignalHandler(this,
                                 static_cast<MessageReceiver::SignalHandler>(&NotificationAnnounce::handleSignal),
                                 m_SignalMethod,
                                 NULL);
}

bool NotificationAnnounce::sendAnnounce(ajn::MsgArg const announceArgs[AJ_ANNOUNCE_NUM_PARAMS], unsigned short int ttl)
{
    GenericLogger* logger = NotificationServiceImpl::getInstance()->getLogger();

    if (m_SignalMethod == 0) {
        if (logger)
            logger->warn(TAG, "signalMethod not set. Can't send signal");
        return false;
    }

    uint8_t flags =  ALLJOYN_FLAG_SESSIONLESS;
    Message msg(*Transport::getInstance()->getBusAttachment());
    QStatus status = Signal(NULL, 0, *m_SignalMethod, announceArgs, AJ_ANNOUNCE_NUM_PARAMS, ttl, flags, &msg);

    if (status != ER_OK) {
        if (logger)
            logger->warn(TAG, "Could not send signal. Status: " + string(QCC_StatusText(status)));
        return false;
    }

    if (logger)
        logger->debug(TAG, "Sent signal successfully");
    return true;
}






