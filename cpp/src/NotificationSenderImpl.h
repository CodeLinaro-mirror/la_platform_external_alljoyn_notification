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

#ifndef NOTIFICATIONSENDERIMPL_H_
#define NOTIFICATIONSENDERIMPL_H_

#include <iostream>
#include <alljoyn/notification/NotificationSender.h>
#include "NotificationConstants.h"

class NotificationSenderImpl : public _NotificationSender {
  public:

    /**
     * Constructor for NotificationSenderImpl
     * @param deviceId
     * @param deviceName
     * @param appId
     * @param appName
     */
    NotificationSenderImpl(std::string const&  deviceId, std::string const& deviceName,
                           std::string const&  appId, std::string const& appName);

    /**
     * Destructor for NotificationSenderImpl
     */
    ~NotificationSenderImpl() { };

    /**
     * Send notification
     * @param messageType       MessageType of message
     * @param notificationText  vector of Notifications
     * @param customAttributes     map of custom Key Value data
     * @param ttl               time to live - time message stays on bus. Defaults to forever
     * @param richNotification  Container for Rich Notification
     * @return success/failure
     */
    bool send(NotificationMessageType messageType,
              std::vector<NotificationText> const& notificationText,
              std::map<std::string, std::string>& customAttributes,
              unsigned short int ttl,
              std::vector<RichAudioUrl> const& richAudioUrl,
              std::string const& richIconUrl, std::string const& cpsObjectPath);

    /**
     * Delete last message that was sent with given MessageType
     * @param messageType MessageType of message to be deleted
     * @return success/failure
     */
    bool deleteLastMsg(NotificationMessageType messageType);


  private:

    /**
     * device Id that will be sent with the Notifications
     */
    std::string m_DeviceId;

    /**
     * device Name that will be sent with the Notifications
     */
    std::string m_DeviceName;

    /**
     * app Id that will be sent with the Notifications
     */
    std::string m_AppId;

    /**
     * app Name that will be sent with the Notifications
     */
    std::string m_AppName;

    /**
     * Tag string for logging
     */
    std::string TAG;
};

#endif /* NOTIFICATIONSENDERIMPL_H_ */
