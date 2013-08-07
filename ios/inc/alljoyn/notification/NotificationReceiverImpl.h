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

#include <vector>
#include "alljoyn/notification/NotificationReceiver.h"
#include "alljoyn/notification/Notification.h"
#include "QNSNotificationReceiver.h"
#include "QNSNotificationReceiverImpl.h"

//Dalit: copied from NotificationReceiverTestImpl
class NotificationReceiverImpl : public ajn::services::NotificationReceiver {
  public:
    NotificationReceiverImpl();
    //NotificationReceiverImpl(QNSNotificationReceiver *qnsnr);  //TODO
    void receive(ajn::services::Notification const& notification);
    //void setApplications(std::string const& listOfApps);

//    ajn::services::Notification notificationHandler; //TODO //dalit
    id<QNSNotificationReceiver> qnsNotificationReceiverHandler; //__autoreleasing
    //TODO do we need distructor?

};

