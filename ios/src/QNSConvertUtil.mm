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

#import "QNSConvertUtil.h"

@implementation QNSConvertUtil

+ (qcc::String)convertNSStringToQCCString:(NSString*) nsstring
{
    return ((qcc::String)[nsstring UTF8String]);
}

+ (NSString*)convertQCCStringtoNSString:(qcc::String) qccstring
{
    return ([NSString stringWithUTF8String:(qccstring.c_str())]);
}

+ (const char*)convertNSStringToConstChar:(NSString*) nsstring
{
    //return([nsstring cStringUsingEncoding:(NSUTF8StringEncoding)]);
    return([nsstring UTF8String]);
}

+ (NSString*)convertConstCharToNSString:(const char*) constchar
{
    if ((constchar == NULL) || (constchar[0] == 0)) { //TODO - check above methods
        return @"";
    } else {
    return([NSString stringWithUTF8String:(constchar)]);
    }
}
@end
