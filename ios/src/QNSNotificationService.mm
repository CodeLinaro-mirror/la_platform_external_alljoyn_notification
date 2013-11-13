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

#import "QNSNotificationService.h"
#import "PropertyStoreAdapter.h"
#import "QSCGenericLogger.h"
#import "QSCGenericLoggerDefaultImpl.h"

@interface QNSNotificationService ()

@property GenericLoggerAdapter* genericLoggerAdapter;
@property id<QSCGenericLogger> currentLogger;
@property GenericLoggerAdapter* prevLogger;
//@property QLogLevel currentLogLevel;

@end

@implementation QNSNotificationService
QNSNotificationSender* qnsSender;

/**
 * Get Instance of NotificationServiceImpl - singleton implementation
 * @return instance
 */

+ (id)sharedInstance
{
    static QNSNotificationService* qnsNotificationService;
    static dispatch_once_t donce;
    dispatch_once(&donce, ^{
        qnsNotificationService = [[self alloc] init];
    });
    return qnsNotificationService;
}

- (id)init
{
    if(self = [super init]) {
        /* set a default logger with a default log level*/
        id<QSCGenericLogger> logger = [[QSCGenericLoggerDefaultImpl alloc] init];
        [self setLogger:logger];
    }
    return self;
}


/**
 *  Initialize Producer side via Transport. Create and
 *  return NotificationSender.
 * @param bus
 * @param store
 * @return NotificationSender instance
 */
- (QNSNotificationSender*)startSendWithBus:(AJNBusAttachment*)bus andPropertyStore:(id<QASPropertyStore>)store
{
    qnsSender = [[QNSNotificationSender alloc] initWithPropertyStore:store];
    
    //NotificationSender* NotificationService::initSend(BusAttachment* bus, PropertyStore* store)
    if (qnsSender)
    {
        qnsSender.senderHandler = ajn::services::NotificationService::getInstance()->initSend((ajn::BusAttachment*)bus.handle,(ajn::services::PropertyStore*)qnsSender.propertyStoreAdapter);
    }
    
    return qnsSender.senderHandler ? qnsSender : nil;
}

/**
 * Initialize Consumer side via Transport.
 * Set NotificationReceiver to given receiver
 * @param bus
 * @param notificationReceiver
 * @return status
 */
- (QStatus)startReceive:(AJNBusAttachment*)bus withReceiver:(id<QNSNotificationReceiver>)qnsNotificationReceiver
{    
    if (!bus) {
        return ER_BAD_ARG_1;
    }
    
    if (!qnsNotificationReceiver) {
        return ER_BAD_ARG_2;
    }
    
    NotificationReceiverAdapter* notificationReceiverAdapter = new NotificationReceiverAdapter(qnsNotificationReceiver);
    if (!notificationReceiverAdapter) {
        if (self.logger)
            [self.logger warnTag:([NSString stringWithFormat:@"%@",[[self class] description]]) text:@"Failed to create adapter."];
        return ER_FAIL;
    }
    
   return (ajn::services::NotificationService::getInstance()->initReceive((ajn::BusAttachment*)bus.handle, notificationReceiverAdapter));
}

/**
 * Stops sender but leaves bus and other objects alive
 */
- (void) shutdownSender
{
    ajn::services::NotificationService::getInstance()->shutdownSender();
}

/**
 * Stops receiving but leaves bus and other objects alive
 */
- (void) shutdownReceiver
{
    ajn::services::NotificationService::getInstance()->shutdownReceiver();
}

/**
 * Cleanup and get ready for shutdown
 */
- (void)shutdown
{
    ajn::services::NotificationService::getInstance()->shutdown();
}

/**
 * Disabling superagent mode. Needs to be called before
 * starting receiver
 * @return status
 */
- (QStatus)disableSuperAgent
{
    return (ajn::services::NotificationService::getInstance()->disableSuperAgent());
}


#pragma mark *** Logger methods ***

/**
 * Receive GenericLogger* to use for logging
 * @param logger Implementation of GenericLogger
 */

- (void)setLogger:(id<QSCGenericLogger>) logger
{
    if (logger) {
        /* save curret logger */
        self.currentLogger = logger;
        /* create GenericLoggerAdapter adapter */
        self.genericLoggerAdapter = new GenericLoggerAdapter(logger);
        /* call setLoger with the adapter and save the prev Logger*/
        self.prevLogger = (GenericLoggerAdapter*)ajn::services::NotificationService::getInstance()->setLogger(self.genericLoggerAdapter);
    } else {
        if (self.currentLogger) {
            [self.currentLogger warnTag:([NSString stringWithFormat:@"%@",[[self class] description]]) text:@"Failed set a logger"];
        }
    }
}

/**
 * Get the currently-configured logger implementation
 * @return logger Implementation of GenericLogger
 */
- (id<QSCGenericLogger>)logger
{
    return self.currentLogger;
}

/**
 * Set log level filter for subsequent logging messages
 * @param newLogLevel enum value
 * @return logLevel enum value that was in effect prior to this change
 */
- (void)setLogLevel:(QLogLevel) newLogLevel;
{
    [self.currentLogger setLogLevel:newLogLevel];
}

/**
 * Get log level filter value currently in effect
 * @return logLevel enum value currently in effect
 */
- (QLogLevel)logLevel;
{
    return [self.currentLogger logLevel];
}

#pragma mark *** ***
/**
 * Virtual method to get the busAttachment used in the service.
 */
- (AJNBusAttachment*)busAttachment
{
    AJNBusAttachment* ajnBusAttachment;
    ajnBusAttachment = [[AJNBusAttachment alloc] initWithHandle:(ajn::services::NotificationService::getInstance()->getBusAttachment())];
    return ajnBusAttachment;
}

/**
 * Get the Version of the NotificationService
 * @return the NotificationService version
 */
- (uint16_t)version
{
    return ajn::services::NotificationService::getInstance()->getVersion();
}

@end
