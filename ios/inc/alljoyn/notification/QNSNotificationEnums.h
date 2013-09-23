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

#ifndef QNSNOTIFICATIONENUMS_H_
#define QNSNOTIFICATIONENUMS_H_

/**
   QNSNotificationEnums class
 */
@interface QNSNotificationEnums : NSObject

/**
 * @constant QNSNotificationMessageType DBus request status return values
 */
    typedef enum { //TODO appledoc enum
    EMERGENCY = 0,            //!< EMERGENCY - Urgent Message
    WARNING = 1,              //!< WARNING  - Warning Message
    INFO = 2,                     //!< INFO - Informational Message
    MESSAGE_TYPE_CNT = 3,     //!< MESSAGE_TYPE_CNT  - Number of Message Types Defined
    UNSET = 4
} QNSNotificationMessageType;

/**
   Convet QNSNotificationMessageType to an NSString format
   @param qnsNMessageType DBus request status
   @return message type in an NSString format(Capital letters)
 */
+ (NSString*)qnsNMessageTypeToString:(QNSNotificationMessageType) qnsNMessageType;

@end
#endif