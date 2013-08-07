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
#import "alljoyn/notification/../../../samples/common/NotificationServiceSampleUtil.h"
#import "QNSNotificationBusListener.h"
#import "QNSPropertyStoreImpl.h"
#include "qcc/String.h"
#import "QNSConvertUtil.h"

@interface QNSNotificationServiceSampleUtil : NSObject

/**
 * static method that prepares the BusAttachment
 * @param logger
 * @return the busattachment created. NULL if failed
 */
- (ajn::BusAttachment*)prepareBusAttachment:(ajn::services::GenericLogger*)logger;

/**
 * static method preparePropertyStore
 * @param appIdHex
 * @param appName
 * @param deviceId
 * @param deviceName
 * @return the property store created. NULL if failed
 */
- (QNSPropertyStoreImpl*)preparePropertyStoreWithAppId:(NSString*)appIdHex AppName:(NSString*)appName deviceID:(NSString*)deviceId deviceName:(NSString*)deviceName;

/**
 * static method prepareAboutService
 * @param bus
 * @param propertyStoreImpl
 * @param busListener
 * @param port
 * @return Qstatus
 */
- (QStatus)prepareAboutService:(ajn::BusAttachment*)bus :(QNSPropertyStoreImpl*)qnsPropertyStoreImpl
                              :(QNSNotificationBusListener*)qnsBusListener :(uint16_t)port;

///**
// * static method aboutServiceAnnounce
// * @return Qstatus
// */
-(QStatus)aboutServiceAnnounce;

/**
 * static method aboutServiceDestory
 * @param bus
 * @param busListener
 * @param port
 */
- (void)aboutServiceDestroy:(ajn::BusAttachment*)bus :(QNSNotificationBusListener*)busListener;

/**
 * adds appropriate addMatch to Consumer application
 * @param bus
 * @return status - success/fail
 */
- (QStatus)addSessionlessMatch:(ajn::BusAttachment*)bus;

@end
