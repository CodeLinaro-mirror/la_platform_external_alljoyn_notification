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

#include "alljoyn/notification/NotificationTransportSuperAgent.h"
#include "alljoyn/notification/NotificationConstants.h"
#include "alljoyn/notification/PayloadAdapter.h"
#include "alljoyn/notification/NotificationService.h"
#include "alljoyn/notification/Transport.h"

using namespace qcc;
using namespace ajn;
using namespace services;
using namespace nsConsts;

NotificationTransportSuperAgent::NotificationTransportSuperAgent(
    BusAttachment* bus, String const& servicePath, QStatus& status, bool isFirstSuperAgent)  :
    NotificationTransport(bus, servicePath, status, AJ_SA_INTERFACE_NAME, TAG_TRANSPORT_SUPERAGENT),
    m_IsFirstSuperAgent(isFirstSuperAgent)
{
    if (status != ER_OK)
        return;

    status =  bus->RegisterSignalHandler(this,
                                         static_cast<MessageReceiver::SignalHandler>(&NotificationTransportSuperAgent::handleSignal),
                                         m_SignalMethod,
                                         NULL);
    GenericLogger* logger = NotificationService::getInstance()->getLogger();
    if (logger) {
        if (status != ER_OK)
            logger->warn(TAG, "Could not register the SignalHandler");
        else
            logger->debug(TAG, "Registered the SignalHandler successfully");
    }
}


void NotificationTransportSuperAgent::handleSignal(const InterfaceDescription::Member* member, const char* srcPath, Message& msg)
{
    GenericLogger* logger = NotificationService::getInstance()->getLogger();
    if (m_IsFirstSuperAgent) {
        m_IsFirstSuperAgent = false;
        if (logger) {
            logger->debug(TAG, "Found first super agent.");
        }

        const char* messageSender = msg->GetSender();
        Transport* transport = Transport::getInstance();

        if (transport->listenToSuperAgent(messageSender) != ER_OK) {
            if (logger)
                logger->warn(TAG, "Could not listen to SuperAgent");
            m_IsFirstSuperAgent = true;     //so that we try again
            return;
        }
    }

    if (logger) {
        String sender = msg->GetSender();
        logger->debug(TAG, "Received Message from super agent: " + sender);
    }

    PayloadAdapter::receivePayload(msg);
}

void NotificationTransportSuperAgent::unregisterHandler(BusAttachment* bus)
{
    bus->UnregisterSignalHandler(this,
                                 static_cast<MessageReceiver::SignalHandler>(&NotificationTransportSuperAgent::handleSignal),
                                 m_SignalMethod,
                                 NULL);
}

void NotificationTransportSuperAgent::setIsFirstSuperAgent(bool isFirstSuperAgent)
{
    m_IsFirstSuperAgent = isFirstSuperAgent;
}






