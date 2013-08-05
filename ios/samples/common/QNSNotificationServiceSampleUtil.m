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

#import "QNSNotificationServiceSampleUtil.h"

@interface QNSNotificationServiceSampleUtil ()

@property NotificationServiceSampleUtil* notificationServiceSampleUtilHandler;
//@property AJNBusAttachment* ajnBusAttachment; //TODO - change to ajn::BusAttachment
@property ajn::BusAttachment* ajnBusAttachment;
@property ajn::BusListener* ajnBusListener;

@end

@implementation QNSNotificationServiceSampleUtil

- (id)init
{
    self.ajnBusAttachment = new ajn::BusAttachment("",false);//TODO: create a proper bus
    self.ajnBusListener = new ajn::BusListener();
    self.notificationServiceSampleUtilHandler = new NotificationServiceSampleUtil;
    return self;
}
//TODO : implement QNSLogger and set it here
/**
 * static method that prepares the BusAttachment
 * @param logger
 * @return the busattachment created. NULL if failed
 */
- (AJNBusAttachment*)prepareBusAttachment:(ajn::services::GenericLogger*)logger
{
    self.ajnBusAttachment = self.notificationServiceSampleUtilHandler->prepareBusAttachment(logger);

    NSLog(@"ajnBusAttachment is %@", self.ajnBusAttachment ? @"<>null" : @"null");
    //if prepareBusAttachment succesfully made - return a referance to AJNBusAttachment
    return self.ajnBusAttachment ? self.ajnBusAttachment: nil;
}


//TODO why do i have this method also at QNSPropertyStoreImpl
///**
// * static method preparePropertyStore
// * @param appIdHex
// * @param appName
// * @param deviceId
// * @param deviceName
// * @return the property store created. NULL if failed
// */
//- (PropertyStoreImpl*)preparePropertyStore:(qcc::String)appIdHex :(qcc::String)appName :(qcc::String)deviceId :(qcc::String) deviceName;
//
//TODO why do i have this method also at QNSPropertyStoreImpl
///**
// * static method prepareAboutService
// * @param bus
// * @param propertyStoreImpl
// * @param port
// * @return Qstatus
// */
//static QStatus prepareAboutService(ajn::BusAttachment*bus, PropertyStoreImpl*propertyStoreImpl, int port);
//
///**
// * static method aboutServiceAnnounce
// * @return Qstatus
// */
- (QStatus)aboutServiceAnnounce
{
    return (self.notificationServiceSampleUtilHandler->aboutServiceAnnounce());
}

/**
 * static method aboutServiceDestory
 * @return void
 */
- (void)aboutServiceDestory
{
    self.notificationServiceSampleUtilHandler->aboutServiceDestroy(self.ajnBusAttachment.handle, self.ajnBusListener);
//    self.notificationServiceSampleUtilHandler->aboutServiceDestory();
}

/**
 * adds appropriate addMatch to Consumer application
 * @param bus
 * @return status - success/fail
 */
- (QStatus)addSessionlessMatch:(AJNBusAttachment*)bus
{
    return (self.notificationServiceSampleUtilHandler->addSessionlessMatch(static_cast<ajn::BusAttachment*>(bus.handle)));
}

@end
