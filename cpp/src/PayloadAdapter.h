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

#ifndef PAYLOADADAPTER_H_
#define PAYLOADADAPTER_H_

#include <iostream>
#include <vector>
#include <map>
#include "alljoyn/Message.h"
#include <alljoyn/notification/NotificationText.h>
#include <alljoyn/notification/RichAudioUrl.h>
#include <alljoyn/notification/NotificationEnums.h>

class PayloadAdapter {
  public:

    /**
     * Constructor of PayloadAdapter
     */
    PayloadAdapter() { };

    /**
     * Destructor of PayloadAdapter
     */
    ~PayloadAdapter() { };

    /**
     * SendPayload Marshals the Arguments to be sent
     * @param deviceId
     * @param deviceName
     * @param appId
     * @param appName
     * @param messageTypeArg
     * @param notificationText
     * @param customAttributes
     * @param ttl
     * @return success/failure
     */
    static bool sendPayload(std::string const& deviceId, std::string const& deviceName,
                            std::string const& appId, std::string const& appName,
                            NotificationMessageType messageType,
                            std::vector<NotificationText> const&  notificationText,
                            std::map<std::string, std::string> const& customAttributes,
                            unsigned short int ttl,
                            std::vector<RichAudioUrl> const&  richAudioUrl,
                            std::string const& richIconUrl, std::string const& cpsObjectPath, int messageId = 0);

    /**
     * ReceivePayload Unmarshals the arguments received
     * @param protoArg
     * @param notificationIdArg
     * @param attributesArg
     * @param notificationsArg
     * @return success/failure
     */
    static void receivePayload(ajn::Message& msg);

    /**
     * ReceiveAnnouncement Unmarshals the arguments received
     * @param serviceName
     * @param busObjectDescriptions
     * @param serviceMetaData
     * @return success/failure
     */
    static bool checkAnnounceForSuperAgent(ajn::Message& msg);


  private:

    /**
     * static MessageId
     */
    static int32_t m_MessageId;

    /**
     * Tag for Logging
     */
    static std::string TAG;
};

#endif /* PAYLOADADAPTER_H_ */

