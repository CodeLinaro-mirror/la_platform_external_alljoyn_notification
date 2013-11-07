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

#import "NotificationReceiverAdapter.h"
#include "QNSNotificationReceiver.h"


using namespace std;
NotificationReceiverAdapter::NotificationReceiverAdapter(id<QNSNotificationReceiver> qnsNotificationReceiverHandler) {
    qnsNotificationReceiverHandler = qnsNotificationReceiverHandler;

}

void NotificationReceiverAdapter::receive(ajn::services::Notification const& notification) {
    
    NSLog(@"calling receive on the NotificationReceiverImpl");
    
    QNSNotification* t_qnsNotification = [[QNSNotification alloc] init];
    t_qnsNotification.notificationHandler = const_cast<ajn::services::Notification*>(&notification);
    [t_qnsNotification createQnsNotificationTextArray];
    [qnsNotificationReceiverHandler receive:t_qnsNotification];
}

//@end

