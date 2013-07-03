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

#ifndef NOTIFICATION_ANNOUNCE_H_
#define NOTIFICATION_ANNOUNCE_H_

#include "NotificationTransport.h"
#include "NotificationConstants.h"

class NotificationAnnounce : public NotificationTransport {
  public:

    /**
     * Constructor for NotificationAnnounce
     * @param bus         - BusAttachment that is used
     * @param servicePath - servicePath of BusObject
     * @param status      - success/failure
     */
    NotificationAnnounce(ajn::BusAttachment* bus,
                         std::string const& servicePath, QStatus& status, bool registerSignalHandler = true);

    /**
     * Destructor of NotificationAnnounce
     */
    ~NotificationAnnounce() { };

    /**
     * Callback when Signal arrives
     * @param member    Method or signal interface member entry.
     * @param srcPath   Object path of signal emitter.
     * @param message   The received message.
     */
    void handleSignal(const ajn::InterfaceDescription::Member* member,
                      const char* srcPath, ajn::Message& msg);

    void unregisterHandler(ajn::BusAttachment* bus);

    bool sendAnnounce(ajn::MsgArg const announceArgs[nsConsts::AJ_ANNOUNCE_NUM_PARAMS], unsigned short int ttl);
};

#endif /* ANNOUNCMENT_H_ */
