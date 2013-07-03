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

#include "NotificationSenderImpl.h"
#include "NotificationServiceImpl.h"
#include <alljoyn/notification/GenericLogger.h>
#include "PayloadAdapter.h"
#include "Transport.h"

using namespace std;
using namespace nsConsts;

NotificationSenderImpl::NotificationSenderImpl(string const& deviceId, string const& deviceName,
                                               string const& appId, string const& appName) :
    _NotificationSender(), m_DeviceId(deviceId), m_DeviceName(deviceName),
    m_AppId(appId), m_AppName(appName), TAG(TAG_NOTSENDER)
{

}

bool NotificationSenderImpl::send(NotificationMessageType messageType,
                                  vector<NotificationText> const& notificationText,
                                  map<string, string>& customAttributes,
                                  uint16_t ttl,
                                  vector<RichAudioUrl> const& richAudioUrl,
                                  string const& richIconUrl, string const& cpsObjectPath)
{
    GenericLogger* logger = NotificationServiceImpl::getInstance()->getLogger();
    if (logger) logger->debug(TAG, "Send Message called");

    //Validations
    if (messageType < 0 || messageType >= MESSAGE_TYPE_CNT) {
        if (logger)
            logger->warn(TAG, "MessageType sent is not a valid MessageType");
        return false;
    }

    if (notificationText.size() == 0) {
        if (logger)
            logger->warn(TAG, "There must be at least one notification defined");
        return false;
    } else if ((TTL_MIN > ttl) || (ttl  > TTL_MAX)) {   // ttl value is not in range
        if (logger)
            logger->warn(TAG, "TTL sent is not a valid TTL value");
        return false;
    }

    Transport* transport = Transport::getInstance();
    string sender = transport->getBusAttachment()->GetUniqueName().c_str();

    return PayloadAdapter::sendPayload(m_DeviceId, m_DeviceName, m_AppId, m_AppName, messageType,
                                       notificationText, customAttributes, ttl, richAudioUrl, richIconUrl, cpsObjectPath);
}

bool NotificationSenderImpl::deleteLastMsg(NotificationMessageType messageType)
{
    GenericLogger* logger = NotificationServiceImpl::getInstance()->getLogger();
    if (logger) logger->debug(TAG, "Delete Last Message called");

    //Validation
    if (messageType < 0 || messageType >= MESSAGE_TYPE_CNT) {
        if (logger)
            logger->warn(TAG, "MessageType sent is not a valid MessageType");
        return false;
    }

    Transport* transport = Transport::getInstance();
    return transport->deleteLastMsg(messageType);
}

