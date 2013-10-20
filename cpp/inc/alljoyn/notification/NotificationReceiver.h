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

#ifndef NOTIFICATIONRECEIVER_H_
#define NOTIFICATIONRECEIVER_H_

#include <alljoyn/notification/Notification.h>

namespace ajn {
namespace services {

/**
 * An Abstract class with function receive. The implementation of this class
 * can be passed in to the initReceive function and will be the callback for
 * when notifications are received
 */
class NotificationReceiver {
  public:

    /**
     * Constructor for NotificationReceiver
     */
    NotificationReceiver() { };

    /**
     * Destructor for NotificationReceiver
     */
    virtual ~NotificationReceiver() { };

    /**
     * Pure abstract function that receives a notification
     * Consumer Application must override this method
     * @param notification the notification that is received
     */
    virtual void receive(Notification const& notification) = 0;
};
} //namespace services
} //namespace ajn

#endif /* NOTIFICATIONRECEIVER_H_ */
