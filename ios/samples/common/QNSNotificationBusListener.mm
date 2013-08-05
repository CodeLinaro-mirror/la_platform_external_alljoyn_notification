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

#import "QNSNotificationBusListener.h"
#import "NotificationBusListener.h"

@interface QNSNotificationBusListener()
@property NotificationBusListener* notificationBusListenerHandler;
@end

@implementation QNSNotificationBusListener

/**
 * Constructor of NotificationBusListener
 * @param sessionPort
 */
- (id)init
{
    self = [super init];
    if (self)
    {
        self.notificationBusListenerHandler = new NotificationBusListener();
    }
    return self;
}

/**
 * AcceptSessionJoiner - Receive request to join session and decide whether to accept it or not
 * @param sessionPort - the port of the request
 * @param joiner - the name of the joiner
 * @param opts - the session options
 * @return true/false
 */
//TODO: SessionOpts should be converted?
- (bool)AcceptSessionJoiner:(uint16_t)sessionPort joinWith:(NSString*)joiner andOpts:(ajn::SessionOpts)opts
{
    return (self.notificationBusListenerHandler->AcceptSessionJoiner((ajn::SessionPort)sessionPort, [joiner cStringUsingEncoding: (NSUTF8StringEncoding)], opts));
}

/**
 * Set the Value of the SessionPort associated with this SessionPortListener
 * @param sessionPort
 */
- (void)setSessionPort:(uint16_t)sessionPort
{
    self.notificationBusListenerHandler->setSessionPort((ajn::SessionPort)sessionPort);
}

/**
 * Get the SessionPort of the listener
 * @return
 */
- (uint16_t)getSessionPort
{
    return(self.notificationBusListenerHandler->getSessionPort());
}
@end
