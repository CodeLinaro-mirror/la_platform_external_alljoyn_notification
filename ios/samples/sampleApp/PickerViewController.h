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


@protocol PickerViewControllerDelegate <NSObject>

-(void)didSelectValue : (NSString*)value usingSegue : (NSString*)srcSegue;

@end

@interface PickerViewController : UITableViewController
    @property (nonatomic, retain) NSArray* values;
@property (nonatomic, retain) NSString* srcSegue;
@property (nonatomic, retain) NSIndexPath* prevSelected;

@property (nonatomic) id<PickerViewControllerDelegate> delegate;

@property (weak, nonatomic) IBOutlet UIBarButtonItem*doneButton;
@property (weak, nonatomic) IBOutlet UIBarButtonItem*cancelButton;


-(IBAction)didTouchDoneButton : (id)sender;
-(IBAction)didTouchCancelButton : (id)sender;
+(id)initWithArray : (NSArray*)values;

@end
