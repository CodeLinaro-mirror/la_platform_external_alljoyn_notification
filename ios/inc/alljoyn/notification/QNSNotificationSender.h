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
#include "QASPropertyStore.h"
#import "PropertyStoreAdapter.h"

/**
   QNSNotificationSender class
 */
@interface QNSNotificationSender : NSObject
///---------------------
/// @name Properties
///---------------------
/** NotificationSender Handler*/
@property ajn::services::NotificationSender* senderHandler;

@property PropertyStoreAdapter* propertyStoreAdapter;


///---------------------
/// @name Initialization
///---------------------

/**
 * Designated initializer
 * @param propertyStore property store
 */
- (QNSNotificationSender*)initWithPropertyStore:(id<QASPropertyStore>)propertyStore;

///---------------------
/// @name Instance methods
///---------------------

/**
 * Send notification
 * @param qnsNotification `qnsNotification` object
 * @param ttl message ttl
 * @return status
 */
- (QStatus)send:(QNSNotification*) qnsNotification ttl:(uint16_t) ttl;

/**
 * Delete last message that was sent with given MessageType
 * @param messageType MessageType of message to be deleted
 * @return status
 */
- (QStatus)deleteLastMsg:(QNSNotificationMessageType) messageType;


@end
