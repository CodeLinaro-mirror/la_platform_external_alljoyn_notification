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
#include "qcc/String.h"

/**
 * QNSConvertUtil class includes a string convert methods
 */
@interface QNSConvertUtil : NSObject

///---------------------
/// @name Class methods
///---------------------

/**
 * Convert NSString to qcc::String
 * @param nsstring String from type NSString
 * @return qcc::String
 */
+ (qcc::String)convertNSStringToQCCString:(NSString*) nsstring;

/**
 * Convert qcc::String to NSString
 * @param qccstring String from type qcc::String
 * @return NSString
 */
+ (NSString*)convertQCCStringtoNSString:(qcc::String) qccstring;

/**
 * Convert NSString to const char
 * @param nsstring String from type NSString
 * @return const char
 */
+ (const char*)convertNSStringToConstChar:(NSString*) nsstring;

/**
 * Convert const char to NSString
 * @param constchar const char
 * @return NSString
 */
+ (NSString*)convertConstCharToNSString:(const char*) constchar;
@end
