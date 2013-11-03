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

#ifndef NOTIFICATIONSENDER_H_
#define NOTIFICATIONSENDER_H_

#include <vector>
#include <map>
#include <alljoyn/notification/Notification.h>
#include <alljoyn/Status.h>
#include <alljoyn/about/PropertyStore.h>

namespace ajn {
namespace services {

/**
 * The class used to send Notifications or delete the last sent Notification
 */
class NotificationSender {
  public:

    /**
     * Constructor for NotificationSenderImpl
     * @param propertyStore - propertyStoreImplementation that includes entries
     * for deviceId, deviceName, appId and appName
     */
    NotificationSender(ajn::services::PropertyStore* propertyStore);

    /**
     * Destructor for NotificationSenderImpl
     */
    ~NotificationSender() { };

    /**
     * Send notification
     * @param notification
     * @param ttl
     * @return
     */
    QStatus send(Notification const& notification, uint16_t ttl);

    /**
     * Delete last message that was sent with given MessageType
     * @param messageType MessageType of message to be deleted
     * @return success/failure
     */
    QStatus deleteLastMsg(NotificationMessageType messageType);


  private:

    /**
     * Device Id that will be sent with the Notifications
     */
    ajn::services::PropertyStore* m_PropertyStore;
    /**
     * Tag String for logging
     */
    qcc::String TAG;
};
} //namespace services
} //namespace ajn

#endif /* NOTIFICATIONSENDER_H_ */
