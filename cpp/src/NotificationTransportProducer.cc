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

#include "alljoyn/notification/NotificationTransportProducer.h"
#include "alljoyn/notification/NotificationConstants.h"
#include "alljoyn/notification/NotificationService.h"
#include "alljoyn/notification/Transport.h"
#include "alljoyn/Message.h"

using namespace ajn;
using namespace services;
using namespace nsConsts;
using namespace qcc;

NotificationTransportProducer::NotificationTransportProducer(BusAttachment* bus,
                                                             String const& servicePath, QStatus& status,
                                                             qcc::String const& interfaceName, uint32_t serialNumber) :
    NotificationTransport(bus, servicePath, status, interfaceName, TAG_TRANSPORT_PRODUCER),
    m_SerialNumber(serialNumber)
{
}

QStatus NotificationTransportProducer::sendSignal(ajn::MsgArg const notificationArgs[AJ_NOTIFY_NUM_PARAMS],
                                                  uint16_t ttl)
{
    GenericLogger* logger = NotificationService::getInstance()->getLogger();

    if (m_SignalMethod == 0) {
        if (logger)
            logger->warn(TAG, "signalMethod not set. Can't send signal");
        return ER_BUS_INTERFACE_NO_SUCH_MEMBER;
    }

    uint8_t flags =  ALLJOYN_FLAG_SESSIONLESS;
    Message msg(*Transport::getInstance()->getBusAttachment());
    QStatus status = Signal(NULL, 0, *m_SignalMethod, notificationArgs, AJ_NOTIFY_NUM_PARAMS, ttl, flags, &msg);

    if (status != ER_OK) {
        if (logger)
            logger->warn(TAG, "Could not send signal. Status: " + String(QCC_StatusText(status)));
        return status;
    }

    m_SerialNumber = msg->GetCallSerial();

    if (logger)
        logger->debug(TAG, "Sent signal successfully");
    return status;
}

QStatus NotificationTransportProducer::deleteLastMsg(NotificationMessageType messageType)
{
    GenericLogger* logger = NotificationService::getInstance()->getLogger();

    if (m_SerialNumber == 0) {
        if (logger)
            logger->debug(TAG, "Unable to delete the last message.  No message on this object.");
        return ER_BUS_INVALID_HEADER_SERIAL;
    }

    QStatus status = CancelSessionlessMessage(m_SerialNumber);
    if (status != ER_OK) {
        if (logger)
            logger->warn(TAG, "Could not delete last message. Status: " + String(QCC_StatusText(status)));
        return status;
    }

    m_SerialNumber = 0;

    if (logger)
        logger->debug(TAG, "Deleted last message successfully");
    return status;
}

