//
//  QNSConvertUtil.m
//  NotificationService.v3
//
//  Created by Siboni, Dalit on 8/6/13.
//  Copyright (c) 2013 Qualcomm. All rights reserved.
//

#import "QNSConvertUtil.h"

@implementation QNSConvertUtil

- (qcc::String)convertNSStringToQCCString:(NSString*)nsString
{
    return ((qcc::String)[nsString UTF8String]);
}

- (NSString*)convertQCCStringtoNSStringTo:(qcc::String)qccString
{
    return ([NSString stringWithUTF8String:(qccString.c_str())]);
}

@end
