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

#ifndef QNSNOTIFICATIONRECEIVER_H_
#define QNSNOTIFICATIONRECEIVER_H_

#import <Foundation/Foundation.h>
#include "NotificationReceiver.h" 
#include "QNSNotification.h"

//@interface QNSNotificationReceiver : NSObject

@protocol QNSNotificationReceiver <NSObject>

/**
 * Pure abstract function that receives a notification
 * Consumer Application must override this method
 * @param notification the notification that is received
 */

- (void)receive:(QNSNotification *)notification;

@end
#endif