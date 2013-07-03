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

#ifndef NOTIFICATION_H_
#define NOTIFICATION_H_

#include <iostream>
#include <vector>
#include <map>
#include "NotificationText.h"
#include "RichAudioUrl.h"
#include "NotificationEnums.h"

class Notification {
  public:

    /**
     * Constructor for Notification
     * @param notificationId  - notificationId of notification
     * @param messageType - messageType of notification
     * @param deviceId - deviceId of notification
     * @param deviceName - deviceName of notification
     * @param appId - appId of notification
     * @param appName - appName of notification
     * @param customAttributes - map of customAttributs of notification
     * @param notificationText - notificationText vector of notification
     */
    Notification(int messageId, NotificationMessageType messageType,
                 std::string const& deviceId, std::string const& deviceName,
                 std::string const& appId, std::string const& appName,
                 std::string const& sender,
                 std::map<std::string, std::string> const& customAttributes,
                 std::vector<NotificationText> const& notificationText,
                 std::vector<RichAudioUrl> const& richAudioUrl,
                 std::string const& richIconUrl, std::string const& cpsObjectPath);

    /**
     * Destructor of Notification
     */
    ~Notification() { };

    /**
     * Get the ProtoVersion
     * @return protoversion
     */
    const int getProtoVersion() const;

    /**
     * Get the device Id
     * @return deviceId
     */
    const std::string& getDeviceId() const;

    /**
     * Get the Device Name
     * @return deviceName
     */
    const std::string& getDeviceName() const;

    /**
     * Get the app Id
     * @return appId
     */
    const std::string& getAppId() const;

    /**
     * Get the app Name
     * @return appName
     */
    const std::string& getAppName() const;

    /**
     * Get the map of customAttributes
     * @return customAttributes
     */
    const std::map<std::string, std::string>& getCustomAttributes() const;

    /**
     * Get the Message Id
     * @return notificationId
     */
    const int getMessageId() const;

    /**
     * Get the Sender
     * @return Sender
     */
    const std::string& getSender() const;

    /**
     * Get the MessageType
     * @return MessageType
     */
    const NotificationMessageType getMessageType() const;

    /**
     * Get the Notification Text
     * @return notificationText
     */
    const std::vector<NotificationText>& getText() const;

    /**
     * Get the Rich Icon Url
     * @return RichIconUrl
     */
    const std::string& getRichIconUrl() const;

    /**
     * Get the Rich Audio Urls
     * @return RichAudioUrl
     */
    const std::vector<RichAudioUrl>& getRichAudioUrl() const;

    /**
     * Get the CPS object path
     * @return CpsObjectPath
     */
    const std::string& getCpsObjectPath() const;

  private:

    /**
     * The Notification's Message Id
     */
    int m_MessageId;

    /**
     * The Notifications Sender
     */
    std::string m_Sender;

    /**
     * The Notifications MessageType
     */
    NotificationMessageType m_MessageType;

    /**
     * The Notification's Device Id
     */
    std::string m_DeviceId;

    /**
     * The Notification's Device Name
     */
    std::string m_DeviceName;

    /**
     * The Notification's App Id
     */
    std::string m_AppId;

    /**
     * The Notification's App Name
     */
    std::string m_AppName;

    /**
     * The map of Custom Attributs
     */
    std::map<std::string, std::string> m_CustomAttributes;

    /**
     * The vector of Notification Texts
     */
    std::vector<NotificationText> m_Text;

    /**
     * The vector of Rich Audio Urls
     */
    std::vector<RichAudioUrl> m_RichAudioUrl;

    /**
     * The rich Icon Url
     */
    std::string m_RichIconUrl;

    /**
     * The CPS object path
     */
    std::string m_CpsObjectPath;

};

#endif /* NOTIFICATION_H_ */

