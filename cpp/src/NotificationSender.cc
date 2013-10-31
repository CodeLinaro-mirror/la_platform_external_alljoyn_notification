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

#include <alljoyn/notification/NotificationSender.h>
#include <alljoyn/notification/NotificationService.h>
#include <alljoyn/services_common/GenericLogger.h>

#include "PayloadAdapter.h"
#include "Transport.h"
#include "NotificationConstants.h"

using namespace ajn;
using namespace services;
using namespace nsConsts;
using namespace qcc;

NotificationSender::NotificationSender(PropertyStore* propertyStore) :
    m_PropertyStore(propertyStore), TAG(TAG_NOTSENDER)
{

}

QStatus NotificationSender::send(Notification const& notification, uint16_t ttl)
{
    GenericLogger* logger = NotificationService::getInstance()->getLogger();
    if (logger) logger->debug(TAG, "Send Message called");

    //Validations
    if (notification.getMessageType() < 0 || notification.getMessageType() >= MESSAGE_TYPE_CNT) {
        if (logger)
            logger->warn(TAG, "MessageType sent is not a valid MessageType");
        return ER_BAD_ARG_1;
    }

    if (notification.getText().size() == 0) {
        if (logger)
            logger->warn(TAG, "There must be at least one notification defined");
        return ER_BAD_ARG_1;
    } else if ((TTL_MIN > ttl) || (ttl  > TTL_MAX)) {   // ttl value is not in range
        if (logger)
            logger->warn(TAG, "TTL sent is not a valid TTL value");
        return ER_BAD_ARG_2;
    }

    return PayloadAdapter::sendPayload(m_PropertyStore,
                                       notification.getMessageType(), notification.getText(),
                                       notification.getCustomAttributes(), ttl, notification.getRichIconUrl(),
                                       notification.getRichAudioUrl(), notification.getRichIconObjectPath(),
                                       notification.getRichAudioObjectPath(), notification.getControlPanelServiceObjectPath());
}

QStatus NotificationSender::deleteLastMsg(NotificationMessageType messageType)
{
    GenericLogger* logger = NotificationService::getInstance()->getLogger();
    if (logger) logger->debug(TAG, "Delete Last Message called");

    //Validation
    if (messageType < 0 || messageType >= MESSAGE_TYPE_CNT) {
        if (logger)
            logger->warn(TAG, "MessageType sent is not a valid MessageType");
        return ER_BAD_ARG_1;
    }

    Transport* transport = Transport::getInstance();
    return transport->deleteLastMsg(messageType);
}

