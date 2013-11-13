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
@class AJNMessageArgument;


@interface QAPProperty : NSObject
@property (nonatomic) NSString* keyName;
@property (nonatomic) NSString* language;
@property (nonatomic)AJNMessageArgument* keyValue;
@property (nonatomic) bool publicProperty;
@property (nonatomic) bool writableProperty;
@property (nonatomic) bool announcableProperty;

/* initializers */
- (id)init;
- (id)initWithKeyName:(NSString*) keyName;
- (id)initWithKeyName:(NSString*) keyName andKeyValue:(AJNMessageArgument*) keyValue;
- (id)initWithKeyName:(NSString*) keyName andKeyValue:(AJNMessageArgument*) keyValue isPublic:(bool) isPublic isWritable:(bool) isWritable isAnnouncable:(bool)isAnnouncable;
- (id)initWithKeyName:(NSString*) keyName andKeyValue:(AJNMessageArgument*) keyValue andLanguage:(NSString*) language isPublic:(bool) isPublic isWritable:(bool) isWritable isAnnouncable:(bool)isAnnouncable;

- (bool)isPublicProperty;
- (bool)isWritableProperty;
- (bool)isAnnouncableProperty;

- (void)flagsSetterIsPublic:(bool) isPublic isWritable:(bool) isWritable isAnnouncable:(bool)isAnnouncable;

@end
