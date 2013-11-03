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

@implementation QNSNotificationSender


- (QNSNotificationSender*)initWith:(id<QASPropertyStore>*) propertyStore
{
    
    //TODO - INIOS-5: find a way to access the PropertyStore Handler of the Ipmlemented Object
//    PropertyStoreImpl* tmpPropertyStore = nil;
    
//    self.senderHandler = new ajn::services::NotificationSender((propertyStore)*propertyStore);//TODO dalit
    return (self);
}

/**
 * Send notification
 * @param notification
 * @param ttl message ttl
 * @return status
 */
- (QStatus)send:(QNSNotification*) qnsNotification :(uint16_t) ttl
{
    NSLog(@"calling cpp send");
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
