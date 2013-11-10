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

@interface QNSNotificationService ()

@property GenericLoggerAdapter* genericLoggerAdapter;
@property GenericLoggerAdapter* prevLogger;
//@property ajn::services::GenericLogger* prevLogger;
@property id<GenericLoggerHandler> prevGenericLoggerHandler;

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
//        NSLog(@"[%@] [%@]", [[self class] description], NSStringFromSelector(_cmd));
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
        NSLog(@"[%@] [%@] Failed to create adapter.", [[self class] description], NSStringFromSelector(_cmd));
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


//GenericLogger* setLogger(GenericLogger* logger);
//GenericLogger* getLogger();

/**
 * Receive GenericLogger* to use for logging
 * @param logger Implementation of GenericLogger
 * @return previous logger
 */
//- (void)setLogger:(id<GenericLoggerHandler>*) logger

//- (id<GenericLoggerHandler>)setLogger:(id<GenericLoggerHandler>*) logger //TODO
- (void)setLogger:(id<GenericLoggerHandler>*) logger //TODO
{
    self.genericLoggerAdapter = new GenericLoggerAdapter(*logger);
    self.prevLogger = (GenericLoggerAdapter*)ajn::services::NotificationService::getInstance()->setLogger((ajn::services::GenericLogger*)self.genericLoggerAdapter);
//    self.prevLogger->setGenericLoggerAdapterHandler(self.prevGenericLoggerHandler);
//    return self.prevGenericLoggerHandler; //TODO dalit
    NSLog(@"[QNSNotificationService] setLogLevel not implemented");
}

/**
 * Get the currently-configured logger implementation
 * @return logger Implementation of GenericLogger
 */
//- (id<GenericLoggerHandler>*)logger; /TODO
- (void)logger;
{
//    (GenericLoggerAdapter*)ajn::services::NotificationService::getInstance()->getLogger(); //TODO
    NSLog(@"[QNSNotificationService] logger not implemented");

}

/**
 * Set log level filter for subsequent logging messages
 * @param newLogLevel enum value
 * @return logLevel enum value that was in effect prior to this change
 */
- (QLogLevel)setLogLevel:(QLogLevel) newLogLevel;
{
    return ((QLogLevel)ajn::services::NotificationService::getInstance()->setLogLevel((ajn::services::Log::LogLevel)newLogLevel));
}

/**
 * Get log level filter value currently in effect
 * @return logLevel enum value currently in effect
 */
- (QLogLevel)logLevel;
{
    return ((QLogLevel)ajn::services::NotificationService::getInstance()->getLogLevel());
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
