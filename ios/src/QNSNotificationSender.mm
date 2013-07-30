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

//- (id) init
//{
//    self.senderHandler = new NotificationSender();
//    return self;
//}
/**
 * Send notification
 * @param notification
 * @param ttl
 * @return
 */
- (bool)send:(QNSNotification *) qnsNotification
            :(uint16_t ) ttl
{
    NSLog( @"SampleApp call Method: %@.", NSStringFromSelector(_cmd));
    //send should build a Notification object by getting all QNSNotification data and send it to send

    NSLog(@"calling cpp send");
    //bool status = (bool)self.senderHandler->send(*qnsNotification.notificationHandler, ttl);
    //QStatus NotificationSender::send(Notification const& notification, uint16_t ttl)
    QStatus sts = self.senderHandler->send(*qnsNotification.notificationHandler, ttl);
    NSLog(@"return status is %u", sts );
//    
//    bool status = (bool)sts;
    //    ER_BAD_ARG_8 = 0x13 /**< Function call argument 8 is invalid */,


    return sts;
}

/**
 * Delete last message that was sent with given MessageType
 * @param messageType MessageType of message to be deleted
 * @return success/failure
 */
- (bool)deleteLastMsg:(QNSNotificationMessageType*)messageType
{
    //TODO: set casting
    //return (self.senderHandler->deleteLastMsg((ajn::services::NotificationMessageType)messageType));
    return true;
}



@end
