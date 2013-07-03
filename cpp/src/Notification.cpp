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

#include <alljoyn/notification/Notification.h>
#include <alljoyn/notification/NotificationService.h>

using namespace std;

Notification::Notification(int messageId,
                           NotificationMessageType messageType, string const& deviceId, string const& deviceName,
                           string const& appId, string const& appName, string const& sender,
                           map<string, string> const& customAttributes,
                           vector<NotificationText> const& notificationText,
                           vector<RichAudioUrl> const& richAudioUrl,
                           string const& richIconUrl, string const& cpsObjectPath) :
    m_MessageId(messageId), m_Sender(sender), m_MessageType(messageType), m_DeviceId(deviceId),
    m_DeviceName(deviceName), m_AppId(appId), m_AppName(appName), m_CustomAttributes(customAttributes),
    m_Text(notificationText), m_RichAudioUrl(richAudioUrl), m_RichIconUrl(richIconUrl),
    m_CpsObjectPath(cpsObjectPath)
{

}

const int Notification::getProtoVersion() const
{
    return NotificationService::PROTO_VERSION;
}

const string& Notification::getDeviceId() const
{
    return m_DeviceId;
}

const string& Notification::getDeviceName() const
{
    return m_DeviceName;
}

const string& Notification::getAppId() const
{
    return m_AppId;
}

const string& Notification::getAppName() const
{
    return m_AppName;
}

const map<string, string>& Notification::getCustomAttributes() const
{
    return m_CustomAttributes;
}

const int Notification::getMessageId() const
{
    return m_MessageId;
}

const vector<NotificationText>& Notification::getText() const
{
    return m_Text;
}

const string& Notification::getSender() const
{
    return m_Sender;
}

const NotificationMessageType Notification::getMessageType() const
{
    return m_MessageType;
}

const std::string& Notification::getRichIconUrl() const
{
    return m_RichIconUrl;
}

const std::vector<RichAudioUrl>& Notification::getRichAudioUrl() const
{
    return m_RichAudioUrl;
}

const std::string& Notification::getCpsObjectPath() const
{
    return m_CpsObjectPath;
}
