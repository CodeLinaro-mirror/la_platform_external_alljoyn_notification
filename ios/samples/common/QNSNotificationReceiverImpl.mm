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

#import "QNSNotificationReceiverImpl.h"
//#import "QNSNotification.h"

@implementation QNSNotificationReceiverImpl

/**
 * creates and returns a NotificiationService
 * @return NotificiationService*
 */

//
//- (id)init {
//    self = [super init];
//    if (self) {
//        //TODO initialize handler
////        // perform initialization of object here
//        
//        NotificationReceiverImpl* notificationReceiverImpl = new NotificationReceiverImpl();
//        notificationReceiverImpl->qnsNotificationReceiverHandler = (id)self;
//    }
//    return self;
//}

- (void)receive:(QNSNotification *)notification
{
    NSLog(@"Calling: %@ on QNSNotificationReceiverImpl", NSStringFromSelector(_cmd));
    //TODO: this methods should print the QNSNotification using VC
    [self.ndelegate showQNSNotification:notification];
    NSLog(@"post");
}


/**
* receive a list of applications to filter by and set the filter
* @param listOfApps
*/

//- (void)setApplications:(NSString*)listOfApps
//{
//    NSLog(@"calling setApplications method")
    //void NotificationReceiverTestImpl::setApplications(qcc::String const& listOfApps) {
    //    std::istringstream iss(listOfApps.c_str());
    //    NSString* singleAppName;
    //    while (std::getline(iss, singleAppName, ';')) {
    //        //insert an element into a vector
    //        m_Applications.push_back(singleAppName.c_str());
    //}   
//}

@end
