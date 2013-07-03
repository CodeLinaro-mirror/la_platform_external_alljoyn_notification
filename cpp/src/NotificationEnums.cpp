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

#include <alljoyn/notification/NotificationEnums.h>

const std::string MessageTypeUtil::MESSAGE_TYPE_STRINGS[3] = { "emergency", "warning", "info" };

const std::string MessageTypeUtil::MEDIA_TYPE_STRINGS[3] = { "UNKNOWN", "ICON", "AUDIO" };

std::string const& MessageTypeUtil::getMessageTypeString(int messageType)
{
    return MESSAGE_TYPE_STRINGS[messageType];
}

NotificationMessageType MessageTypeUtil::getMessageType(int messageType)
{
    return (NotificationMessageType) messageType;
}

int MessageTypeUtil::getNumMessageTypes()
{
    return (int) MESSAGE_TYPE_CNT;
}

std::string const& MessageTypeUtil::getMediaTypeString(int mediaType)
{
    return MEDIA_TYPE_STRINGS[mediaType];
}


