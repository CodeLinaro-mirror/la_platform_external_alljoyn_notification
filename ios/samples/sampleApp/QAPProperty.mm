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

#import "QAPProperty.h"

@interface QAPProperty ()


@end

@implementation QAPProperty

/* initializers */
- (id)init
{
    [self flagsSetterIsPublic:false isWritable:false isAnnouncable:false];
    [self setLanguage:@""];
    return self;
}

- (id)initWithKeyName:(NSString*) keyName
{
    self = [super init];
    if (self)
    {
        self.keyName = keyName;
    }
    return self;
}

- (id)initWithKeyName:(NSString*) keyName andKeyValue:(AJNMessageArgument*) keyValue
{
    self = [super init];
    if (self)
    {
        self.keyName = keyName;
        self.keyValue = keyValue;
    }
    return self;
}

- (id)initWithKeyName:(NSString*) keyName andKeyValue:(AJNMessageArgument*) keyValue isPublic:(bool) isPublic isWritable:(bool) isWritable isAnnouncable:(bool)isAnnouncable
{
    self = [super init];
    if (self)
    {
        self.keyName = keyName;
        self.keyValue = keyValue;
        [self flagsSetterIsPublic:isPublic isWritable:isWritable isAnnouncable:isAnnouncable];
    }
    return self;
}
- (id)initWithKeyName:(NSString*) keyName andKeyValue:(AJNMessageArgument*) keyValue andLanguage:(NSString*) language isPublic:(bool) isPublic isWritable:(bool) isWritable isAnnouncable:(bool)isAnnouncable
{
    self = [super init];
    if (self)
    {
        self.keyName = keyName;
        self.keyValue = keyValue;
        [self setLanguage:language];
        [self flagsSetterIsPublic:isPublic isWritable:isWritable isAnnouncable:isAnnouncable];

    }
    return self;
}

- (bool)isPublicProperty
{
    return self.publicProperty;
}

- (bool)isWritableProperty
{
    return self.writableProperty;
}

- (bool)isAnnouncableProperty
{
    return self.announcableProperty;
}

- (void)flagsSetterIsPublic:(bool) isPublic isWritable:(bool) isWritable isAnnouncable:(bool)isAnnouncable
{
    [self setPublicProperty:isPublic];
    [self setWritableProperty:isWritable];
    [self setAnnouncableProperty:isAnnouncable];
}

@end
