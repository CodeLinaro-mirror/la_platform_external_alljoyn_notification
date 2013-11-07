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
#import "NotificationReceiverAdapter.h"
#include "QNSNotificationReceiver.h"
#include "QNSNotificationSender.h"
#include "QASPropertyStoreImpl.h"
#import "AJNBusAttachment.h"
#import "GenericLoggerAdapter.h"
#import "GenericLoggerHandler.h"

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
+ (id)sharedInstance;

/**
 *  Initialize Producer side via Transport. Create and
 *  return NotificationSender.
   @param bus ajn bus
   @param store property store
   @return NotificationSender instance
 */

- (QNSNotificationSender*)startSendWithBus:(AJNBusAttachment*)bus andPropertyStore:(id<QASPropertyStore>)store;
/**
 * Initialize Consumer side via Transport.
 * Set NotificationReceiver to given receiver
 * @param bus ajn bus
 * @param notificationReceiver notification receiver
 * @return status
 */
- (QStatus)startReceive:(AJNBusAttachment*)bus withReceiver:(id<QNSNotificationReceiver>)qnsNotificationReceiver;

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
//- (id<GenericLoggerHandler>*)setLogger:(id<GenericLoggerHandler>*) logger; //TODO
- (void)setLogger:(id<GenericLoggerHandler>*) logger;

/**
 * Get the currently-configured logger implementation
 * @return logger Implementation of GenericLogger
 */
//- (id<GenericLoggerHandler>*)logger; //TODO
- (void)logger;


/**
 * Set log level filter for subsequent logging messages
 * @param newLogLevel enum value
 * @return logLevel enum value that was in effect prior to this change
 */
- (QLogLevel)setLogLevel:(QLogLevel) newLogLevel;

/**
 * Get log level filter value currently in effect
 * @return logLevel enum value currently in effect
 */
- (QLogLevel)logLevel;

/**
 * Virtual method to get the busAttachment used in the service.
 */
- (ajn::BusAttachment*)busAttachment;

/**
 * Get the Version of the NotificationService
 * @return the NotificationService version
 */
- (uint16_t)version;

@end
