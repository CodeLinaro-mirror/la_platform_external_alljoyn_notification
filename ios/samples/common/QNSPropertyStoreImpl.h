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

#import <UIKit/UIKit.h>
#include "QNSPropertyStore.h"
#include "PropertyStoreImpl.h"
#include "NotificationServiceSampleUtil.h"
#include "AJNBusAttachment.h"
//#include "alljoyn/BusAttachment.h"
//#include <alljoyn/Status.h>
#include "AJNStatus.h"


@interface QNSPropertyStoreImpl : NSObject  <QNSPropertyStore>

    @property PropertyStoreImpl* propertyStoreImplHandler; //TODO:do we need that?
@property (nonatomic) ajn::BusAttachment* ajnBusAttachment; //TODO: do we need this as a property?

-(QNSPropertyStoreImpl*)preparePropertyStore : (NSString*)appIdHex : (NSString*)appName : (NSString*)deviceId : (NSString*)deviceName;

-(QStatus)prepareAboutService : (AJNBusAttachment*)bus : (QNSPropertyStoreImpl*)qnsPropertyStoreImpl : (int)port;

///**
// * Filter has three possible values ANNOUNCE, READ,WRITE
// * READ is for data that is marked as read
// * ANNOUNCE is for data that is marked as announce
// * WRITE is for data that is marked as write
// */
//typedef enum {
//    QNSANNOUNCE, //!< ANNOUNCE Property that has  ANNOUNCE  enabled
//    QNSREAD,    //!< READ     Property that has READ  enabled
//    QNSWRITE,   //!< WRITE    Property that has  WRITE  enabled
//} QNSFilter;


/**
 * Calls Reset() implemented only for  ConfigService
 * @return status
 */
-(QStatus)Reset;

/**
 *
 * @param[in] languageTag is the language to use for the action can be NULL meaning default.
 * @param[in] filter describe which properties to read.
 * @param[out] all reference to MsgArg
 * @return status
 */
-(QStatus)ReadAll : (char*)languageTag : (QNSFilter)filter : (ajn::MsgArg)all;
/**
 *
 * @param[in] name of the property
 * @param[in] languageTag is the language to use for the action can be NULL meaning default.
 * @param[in] value is a pointer to the data to change.
 * @return status
 */
-(QStatus)Update : (char*) name : (char*)languageTag : (ajn::MsgArg*)value;
/**
 *
 * @param[in] name of the property
 * @param[in] languageTag is the language to use for the action can't be NULL.
 * @return[in] status
 */
-(QStatus)Delete : (char*) name : (char*)languageTag;


@end
