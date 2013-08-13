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
#import "PickerViewController.h"
#import "QNSNotificationReceiverImpl.h"

@interface ViewController : UIViewController <UITextFieldDelegate, PickerViewControllerDelegate, QNSNotificationReceiverImplDelegate>

@property (nonatomic, retain) NSMutableArray*messageTypeArray;
@property (nonatomic, retain) NSMutableArray*colorArray;
@property (nonatomic, retain) NSMutableArray*langArray;

@property (weak, nonatomic) IBOutlet UITextField*appNameTextField;
@property (weak, nonatomic) IBOutlet UISegmentedControl*appModeSegmentController;
@property (weak, nonatomic) IBOutlet UITextField*notificationEnTextField;
@property (weak, nonatomic) IBOutlet UILabel*defaultLangLabel;
@property (weak, nonatomic) IBOutlet UITextField*notificationLangTextField;
@property (weak, nonatomic) IBOutlet UILabel*ttlLabel;
@property (weak, nonatomic) IBOutlet UITextField*ttlTextField;
@property (weak, nonatomic) IBOutlet UIButton*langButton;
@property (weak, nonatomic) IBOutlet UILabel*audioLabel;
@property (weak, nonatomic) IBOutlet UITextField*audioTextField;
@property (weak, nonatomic) IBOutlet UISwitch*audioSwitch;
@property (weak, nonatomic) IBOutlet UILabel*iconLabel;
@property (weak, nonatomic) IBOutlet UITextField*iconTextField;
@property (weak, nonatomic) IBOutlet UISwitch*iconSwitch;
@property (weak, nonatomic) IBOutlet UIButton*messageTypeButton;
@property (weak, nonatomic) IBOutlet UILabel*messageTypeLabel;
@property (weak, nonatomic) IBOutlet UIButton*colorButton;
@property (weak, nonatomic) IBOutlet UIButton*sendNotificationButton;
@property (weak, nonatomic) IBOutlet UIScrollView*notificationScrollView;
@property (weak, nonatomic) IBOutlet UIButton*shutdownButton;
@property (weak, nonatomic) IBOutlet UIButton *consumerLangButton;
@property (weak, nonatomic) IBOutlet UITextView*notificationTextView;

-(IBAction)didTouchShutdownButton : (id)sender;
-(IBAction)appNameDidEndEditing : (id)sender;
-(IBAction)appNameDidBegin : (id)sender;
-(IBAction)appModeSegmentCtrlValueChanged : (id)sender;
-(IBAction)didTouchSendNotificationButton : (id)sender;
-(IBAction)didChangeAudioSwitchValue : (id)sender;
-(IBAction)didChangeIconSwitchValue : (id)sender;
@end
