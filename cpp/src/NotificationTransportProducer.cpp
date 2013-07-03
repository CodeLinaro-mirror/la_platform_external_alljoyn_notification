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

#include "NotificationTransportProducer.h"
#include "NotificationConstants.h"
#include "NotificationServiceImpl.h"
#include "Transport.h"
#include "alljoyn/Message.h"

using namespace nsConsts;
using namespace ajn;
using namespace std;

NotificationTransportProducer::NotificationTransportProducer(BusAttachment* bus,
                                                             string const& servicePath, QStatus& status,
                                                             std::string const& interfaceName, uint32_t serialNumber) :
    NotificationTransport(bus, servicePath, status, interfaceName, TAG_TRANSPORT_PRODUCER),
    m_SerialNumber(serialNumber)
{
}

bool NotificationTransportProducer::sendSignal(ajn::MsgArg const notificationArgs[AJ_NOTIFY_NUM_PARAMS],
                                               unsigned short int ttl)
{
    GenericLogger* logger = NotificationServiceImpl::getInstance()->getLogger();

    if (m_SignalMethod == 0) {
        if (logger)
            logger->warn(TAG, "signalMethod not set. Can't send signal");
        return false;
    }

    uint8_t flags =  ALLJOYN_FLAG_SESSIONLESS;
    Message msg(*Transport::getInstance()->getBusAttachment());
    QStatus status = Signal(NULL, 0, *m_SignalMethod, notificationArgs, AJ_NOTIFY_NUM_PARAMS, ttl, flags, &msg);

    if (status != ER_OK) {
        if (logger)
            logger->warn(TAG, "Could not send signal. Status: " + string(QCC_StatusText(status)));
        return false;
    }

    m_SerialNumber = msg->GetCallSerial();

    if (logger)
        logger->debug(TAG, "Sent signal successfully");
    return true;
}

bool NotificationTransportProducer::deleteLastMsg(NotificationMessageType messageType)
{
    GenericLogger* logger = NotificationServiceImpl::getInstance()->getLogger();

    if (m_SerialNumber == 0) {
        if (logger)
            logger->debug(TAG, "Unable to delete the last message.  No message on this object.");
        return false;
    }

    QStatus status = CancelSessionlessMessage(m_SerialNumber);
    if (status != ER_OK) {
        if (logger)
            logger->warn(TAG, "Could not delete last message. Status: " + string(QCC_StatusText(status)));
        return false;
    }

    m_SerialNumber = 0;

    if (logger)
        logger->debug(TAG, "Deleted last message successfully");
    return true;

}

