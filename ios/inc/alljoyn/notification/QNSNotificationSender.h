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

#import <Foundation/Foundation.h>
#include "NotificationSender.h"
#include "Notification.h"
#include "NotificationEnums.h"
#include "QNSNotificationEnums.h"
#include "QNSNotification.h"

@interface QNSNotificationSender : NSObject

//@property NotificationSender* nSender; //TODO nonatomic strong?
@property ajn::services::NotificationSender* senderHandler; //TODO nonatomic strong?

//- (id)init;

/**
 * Send notification
 * @param notification
 * @param ttl
 * @return
 */
- (bool)send:(QNSNotification *) qnsNotification
            :(uint16_t ) ttl;

/**
 * Delete last message that was sent with given MessageType
 * @param messageType MessageType of message to be deleted
 * @return success/failure
 */
- (bool)deleteLastMsg:(QNSNotificationMessageType *) messageType;


/**
 * Constructor for NotificationSenderImpl
 * @param deviceId
 * @param deviceName
 * @param appId
 * @param appName
// */
//NotificationSender(qcc::String const&  deviceId, qcc::String const& deviceName,
//                   qcc::String const&  appId, qcc::String const& appName);
//




@end
