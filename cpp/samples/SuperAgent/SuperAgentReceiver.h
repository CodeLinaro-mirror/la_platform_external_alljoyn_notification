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

#ifndef SUPERAGENT_RECEIVER_H_
#define SUPERAGENT_RECEIVER_H_

#include <vector>
#include "alljoyn/notification/NotificationReceiver.h"
#include "alljoyn/notification/Notification.h"

/**
 * Class that will receive Notifications and pass them on in the superAgent interface.
 * Implements NotificationReceiver
 * Receives list of applications to filter by and will only forward notifications
 * from those applications
 */
class SuperAgentReceiver : public ajn::services::NotificationReceiver {
  public:

    /**
     * Constructor
     */
    SuperAgentReceiver();

    /**
     * Destructor
     */
    ~SuperAgentReceiver();

    /**
     * Receive - function that receives a notification and passes it on as part of the
     * superAgent interface
     * @param notification
     */
    void receive(ajn::services::Notification const& notification);

    /**
     * receive a list of applications to filter by and set the filter
     * @param listOfApps
     */
    void setApplications(qcc::String const& listOfApps);

  private:

    /**
     * vector of applications to filter by
     */
    std::vector<qcc::String> m_Applications;
};

#endif /* SUPERAGENT_RECEIVER_H_ */
