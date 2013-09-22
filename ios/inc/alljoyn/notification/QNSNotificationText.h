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
#include "NotificationText.h"

/**
   QNSNotificationText class
 */
@interface QNSNotificationText : NSObject

///---------------------
/// @name Properties
///---------------------
/** cpp notificationText Handler*/
@property ajn : : services : : NotificationText * notificationTextHandler;
/** The notification language*/
@property (nonatomic, strong) NSString* language;
/** The notification text*/
@property (nonatomic, strong) NSString* text;

- (QNSNotificationText*)initWithLang:(NSString*) language andText:(NSString*) text;

/**
 * Set Language for Notification
 * @param language
 */
- (void)setLanguage:(NSString*) language;

/**
 * Get Language for Notification
 * @return language
 */
- (NSString*)getLanguage;

/**
 * Set Text for Notification
 * @param text
 */
- (void)setText:(NSString*) text;

/**
 * Get Text for Notification
 * @return text
 */
- (NSString*)getText;

@end
