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
#import "NotificationService.h"
#import "NotificationReceiverImpl.h"
#include "QNSNotificationReceiver.h"
#include "QNSNotificationSender.h"
#include "QNSPropertyStoreImpl.h"

/**
 QNSNotificationService class
 */
@interface QNSNotificationService : NSObject

///---------------------
/// @name Properties
///---------------------

/** notificationService Handler*/
@property ajn::services::NotificationService* notificationServiceHandler;

/**
 * Get Instance of QNSNotificationServiceImpl
 * @return instance
 */
- (id)init;

- (void)getConfigData:(QNSPropertyStoreImpl*) myPropertyStore withDeviceId:(ajn::MsgArg*) deviceId andDeviceName:(ajn::MsgArg*) deviceName andAppId:(ajn::MsgArg*) appId andAppName:(ajn::MsgArg*) appName;

/**
 *  Initialize Producer side via Transport. Create and
 *  return NotificationSender.
 @param bus ajn bus
 @param store property store
 @return NotificationSender instance
 */

- (QNSNotificationSender*)startSend:(ajn::BusAttachment* )bus :(QNSPropertyStoreImpl*)store;

/**
 * Initialize Consumer side via Transport.
 * Set NotificationReceiver to given receiver
 * @param bus ajn bus
 * @param notificationReceiver notification receiver
 * @return status
 */
- (QStatus)startReceive:(ajn::BusAttachment*)bus withReceiver:(id<QNSNotificationReceiver>)qnsNotificationReceiver;

/**
 * Stops sender but leaves bus and other objects alive
 */
- (void) shutdownSender;

/**
 * Stops receiving but leaves bus and other objects alive
 */
- (void) shutdownReceiver;

/**
 * Cleanup and get ready for shutdown
 */
- (void)shutdown;

/**
 * Disabling superagent mode. Needs to be called before
 * starting receiver
 * @return status
 */
- (QStatus)disableSuperAgent;

/**
 * Receive GenericLogger* to use for logging
 * @param logger Implementation of GenericLogger
 * @return previous logger
 */
- (ajn::services::GenericLogger*)setLogger:(ajn::services::GenericLogger*) logger;

/**
 * Get the currently-configured logger implementation
 * @return logger Implementation of GenericLogger
 */
- (ajn::services::GenericLogger*)getLogger;

/**
 * Set log level filter for subsequent logging messages
 * @param newLogLevel enum value
 * @return logLevel enum value that was in effect prior to this change
 */
- (ajn::services::Log::LogLevel)setLogLevel:(ajn::services::Log::LogLevel) newLogLevel;

/**
 * Get log level filter value currently in effect
 * @return logLevel enum value currently in effect
 */
- (ajn::services::Log::LogLevel)getLogLevel;

/**
 * Virtual method to get the busAttachment used in the service.
 */
- (ajn::BusAttachment*)getBusAttachment;

/**
 * Get the Version of the NotificationService
 * @return the NotificationService version
 */
- (uint16_t)getVersion;

@end
