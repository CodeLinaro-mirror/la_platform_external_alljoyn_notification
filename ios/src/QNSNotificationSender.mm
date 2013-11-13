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

#import "QNSNotificationSender.h"
#import "PropertyStoreAdapter.h"

@interface QNSNotificationSender ()


@end

@implementation QNSNotificationSender


- (QNSNotificationSender*)initWithPropertyStore:(id<QASPropertyStore>) propertyStore
{
    //TODO - INIOS-5: find a way to access the PropertyStore Handler of the Ipmlemented Object
    self.propertyStoreAdapter =  new PropertyStoreAdapter(propertyStore);
    if ( self.propertyStoreAdapter) {
        self.senderHandler = new ajn::services::NotificationSender(self.propertyStoreAdapter);//TODO dalit
        return self;
    }
    return nil;
}

/**
 * Send notification
 * @param notification
 * @param ttl message ttl
 * @return status
 */
- (QStatus)send:(QNSNotification*) qnsNotification ttl:(uint16_t) ttl
{
    NSLog(@"[%@] [%@]", [[self class] description], NSStringFromSelector(_cmd));
    return (self.senderHandler->send(*qnsNotification.notificationHandler, ttl));
}

/**
 * Delete last message that was sent with given MessageType
 * @param messageType MessageType of message to be deleted
 * @return status
 */
- (QStatus)deleteLastMsg:(QNSNotificationMessageType)messageType
{
    return(self.senderHandler->deleteLastMsg((ajn::services::NotificationMessageType)messageType));
}


@end
