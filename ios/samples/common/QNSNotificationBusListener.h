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
#include "alljoyn/Session.h"
#import "NotificationBusListener.h"


@interface QNSNotificationBusListener : NSObject
@property NotificationBusListener* notificationBusListenerHandler; //TODO: required by aboutServiceDestroy, prepareAboutService

/**
 * Constructor of NotificationBusListener
 * @param sessionPort
 */
- (id)init;

/**
 * AcceptSessionJoiner - Receive request to join session and decide whether to accept it or not
 * @param sessionPort - the port of the request
 * @param joiner - the name of the joiner
 * @param opts - the session options
 * @return true/false
 */
- (bool)AcceptSessionJoiner:(uint16_t) sessionPort joinWith:(NSString*) joiner andOpts:(ajn::SessionOpts) opts;

/**
 * Set the Value of the SessionPort associated with this SessionPortListener
 * @param sessionPort
 */
- (void)setSessionPort:(uint16_t) sessionPort;

/**
 * Get the SessionPort of the listener
 * @return
 */
- (uint16_t)getSessionPort;

@end
