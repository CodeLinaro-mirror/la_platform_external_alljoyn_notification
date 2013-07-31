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

#include "NotificationReceiverImpl.h"
#import "QNSNotificationReceiver.h"

@protocol QNSNotificationReceiverImplDelegate <NSObject>

-(void)showQNSNotification : (QNSNotification*)qnsNotification;


@end

@interface QNSNotificationReceiverImpl : NSObject <QNSNotificationReceiver>
    @property (nonatomic) id<QNSNotificationReceiverImplDelegate> ndelegate;
//class NotificationReceiverTestImpl: public NotificationReceiver {

//- (id)init;
//- (void)receive:(QNSNotification *)notification;
//- (void)setApplications:(NSString*)listOfApps;


@end
