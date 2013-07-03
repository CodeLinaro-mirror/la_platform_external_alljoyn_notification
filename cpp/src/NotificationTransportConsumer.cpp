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

#include "NotificationTransportConsumer.h"
#include "NotificationConstants.h"
#include "PayloadAdapter.h"
#include "NotificationServiceImpl.h"

using namespace ajn;
using namespace std;
using namespace nsConsts;

NotificationTransportConsumer::NotificationTransportConsumer(
    BusAttachment* bus, string const& servicePath, QStatus& status) :
    NotificationTransport(bus, servicePath, status, AJ_NOTIFICATION_INTERFACE_NAME, TAG_TRANSPORT_CONSUMER)
{
    if (status != ER_OK)
        return;

    // register the signal handler
    status =  bus->RegisterSignalHandler(this,
                                         static_cast<MessageReceiver::SignalHandler>(&NotificationTransportConsumer::handleSignal),
                                         m_SignalMethod,
                                         NULL);
    GenericLogger* logger = NotificationServiceImpl::getInstance()->getLogger();
    if (logger) {
        if (status != ER_OK)
            logger->warn(TAG, "Could not register the SignalHandler");
        else
            logger->debug(TAG, "Registered the SignalHandler successfully");
    }
}


void NotificationTransportConsumer::handleSignal(const InterfaceDescription::Member* member, const char* srcPath, Message& msg)
{
    GenericLogger* logger = NotificationServiceImpl::getInstance()->getLogger();
    if (logger) {
        logger->debug(TAG, "Received Message from producer.");
    }
    PayloadAdapter::receivePayload(msg);
}

void NotificationTransportConsumer::unregisterHandler(BusAttachment* bus)
{
    bus->UnregisterSignalHandler(this,
                                 static_cast<MessageReceiver::SignalHandler>(&NotificationTransportConsumer::handleSignal),
                                 m_SignalMethod,
                                 NULL);
}






