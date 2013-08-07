//
//  QNSConvertUtil.h
//  NotificationService.v3
//
//  Created by Siboni, Dalit on 8/6/13.
//  Copyright (c) 2013 Qualcomm. All rights reserved.
//

#import <Foundation/Foundation.h>
#include "qcc/String.h"


@interface QNSConvertUtil : NSObject
- (qcc::String)convertNSStringToQCCString:(NSString*)nsString;

- (NSString*)convertQCCStringtoNSStringTo:(qcc::String)qccString;

@end
