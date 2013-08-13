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

#import "ViewController.h"
#import "QNSNotificationService.h"  //Must?
#import "SampleLogger.h"
#import "QNSNotificationText.h"
#import "PickerViewController.h"
#import "QNSNotificationReceiverImpl.h"
#import "QNSPropertyStoreImpl.h"
//#import "NotificationServiceSampleUtil.h"
#import "QNSNotificationServiceSampleUtil.h"
#import "QNSNotification.h"
#import "QNSNotificationReceiver.h"
#import "QNSNotificationReceiverImpl.h"
#import "BusAttachment.h"

#define APP_NAME "testappName"
#define APP_ID "2826752ae35c416a82bcef272c55eace"
#define SERVICE_PORT 900

//TODO:
//1. free Notification Obc -cpp+obj-c
//2. shutdown fail (producer on-off-on
//3. set all handlers to be pricate+test

//TODO CONSUMER
//1. check why segue change the UI
//NSLog(@"refresh vc");
//[self setControllersUI]; //TODO
//2. set logic of classes
//3. confirm method are compleated


static const uint16_t TTL_MIN = 30;
static const uint16_t TTL_MAX = 43200;


//__autoreleasing id<QNSNotificationReceiver>* Receiver;

@interface ViewController ()
{
    //Consumer
    QNSNotificationService* conService; //TODO
    QNSNotificationReceiverImpl* Receiver;//TODO is const ???
}

- (void)printNotificationTextArr:(NSMutableArray *) arr;
- (void)showProducerElements:(BOOL) pFlag;
- (void)showConsumerElements:(BOOL) pFlag;
- (bool)textFieldIsValid:(NSString *) txt;
- (NSString*)revertMessageType:(QNSNotificationMessageType) qMsgType;
- (NSString*)convertToLangCode:(NSString*)value;
- (NSString*)revertLangCode:(NSString*)code;
- (void)showQNSNotification:(QNSNotification *)qnsNotification;
- (void)addUITextViewToScrollView:(NSString*)ntext;



//About
//@property (nonatomic, strong) AJNBusAttachment* busAttachment;
@property (nonatomic) ajn::BusAttachment* busAttachment;

@end

@implementation ViewController

PickerViewController *vc;
QNSNotificationReceiverImpl *qnrImpl;


//Producer
QNSNotificationSender* nSender;
QNSNotification* notification;
QNSNotificationService* prodService;
QNSNotificationServiceSampleUtil* qnsNSSUtil;
QNSNotificationBusListener* qnsNotificationBusListener;
NSMutableArray *notificationTextArr;
NSMutableDictionary* customAttributesDictionary;
NSMutableArray *richAudioUrlArray;

//Producerdefault parameter
NSString* device_id = @"123456";
NSString* device_name = @"testdeviceName";
NSString* app_id = @"2826752ae35c416a82bcef272c55eace";
NSString* defaultAppName = @"DISPLAY_ALL";
NSString* defaultAppNameTextLabel;
NSString* appName;
NSString* defaultTTL;
NSString* defaultConsumerButtonLabel;
uint16_t nttl;
NSString* nsender = @"iSkoot";
NSString* controlPanelServiceObjectPath = @"c/p/s/ObjectPath"; //TODO - askIgal
NSString* otherLang;
NSString* consumerLang;
NSString* color;
NSString* richIconUrl;
QNSNotificationMessageType messageType;
NSString* defaultMessageType;

bool hasEnNotificationText;
bool hasOtherLangNotificationText;
bool ttlIsValid;
bool isProducerOn = false;
bool isConsumerOn = false;
bool hasAppName = false;

SampleLogger* myLogger;
QNSPropertyStoreImpl* qnsPropertyStoreImpl;
QStatus status;
UIAlertView* alert;
int notificationCnt = 0;

- (void)viewDidLoad
{
    [super viewDidLoad];       
    [self loadNewSession];
}

- (void)loadNewSession
{
    self.langArray = [[NSMutableArray alloc] initWithObjects:@"English",@"Hebrew",@"Russian",nil];
    self.appModeSegmentController.momentary = true;
    [self.appNameTextField setTextColor:[UIColor grayColor]];

    //set Producer delegates (so calling clear text can work)
    self.notificationEnTextField.delegate = self;
    self.notificationLangTextField.delegate = self;
    self.ttlTextField.delegate = self;
    self.audioTextField.delegate = self;
    self.iconTextField.delegate = self;
    self.appNameTextField.delegate = self;    
    
    //save the default from GUI
    defaultTTL = self.ttlTextField.text;
    defaultMessageType = self.messageTypeButton.titleLabel.text ;
    defaultAppNameTextLabel = self.appNameTextField.text; //save default caption text: "Application name"
    defaultConsumerButtonLabel = self.consumerLangButton.titleLabel.text;
    [ self showProducerElements: false];
    [ self showConsumerElements: false];
}

- (void)didReceiveMemoryWarning
{    [super didReceiveMemoryWarning];
    // Dispose of any resources that can be recreated.
}


//- (void)applicationWillTerminate:(UIApplication *)application
//{
//    NSLog(@"applicationWillTerminate");
//    [self didTouchShutdownButton:nil];
//}

#pragma mark-IBAction Methods
- (IBAction)didTouchShutdownButton:(id)sender
{
    if (isConsumerOn)
        [self stopConsumer];
    if (isProducerOn) 
        [self stopProducer];
    
    self.shutdownButton.alpha = false;
}

- (IBAction)appModeSegmentCtrlValueChanged:(id)sender
{
    // selectedSegmentIndex - titleForSegmentAtIndex
    // 0 - Producer
    // 1 - Consumer
    // 2 - Both
    
    int appMode;
    
    appMode = self.appModeSegmentController.selectedSegmentIndex;
    NSLog(@"selectedSegmentIndex is %ld", (long)self.appModeSegmentController.selectedSegmentIndex);
    
    switch (appMode) {
        case 0: //producer
            if (isProducerOn) {
                [self stopProducer];
                //TODO: set bg color to gray
            }
            else {
                [self startProducer];
                //TODO: revert bg color
            }
            break;
        case 1:
            if (isConsumerOn) {
                [self stopConsumer];
                //TODO: set bg color to gray
            } else {
                [self startConsumer];
                //TODO: revert bg color
            }
            break;
    }
    
    [self setControllersUI];
}

- (void)addUITextViewToScrollView:(NSString*)ntext
{
    CGRect scrollViewFrame = self.notificationScrollView.frame;
    CGFloat txtViewHeight = 15;
    CGFloat txtViewSpace = 1;
    CGFloat txtViewOriginX = 0;
    CGFloat txtViewOriginY = 0;
    
    CGRect tvFrame = CGRectMake(txtViewOriginX, txtViewOriginY, scrollViewFrame.size.width, txtViewHeight);
    tvFrame.origin.y = txtViewOriginY + (txtViewHeight + txtViewSpace) * notificationCnt;
    UITextView *newView = [[UITextView alloc] initWithFrame:tvFrame];
    [newView setBackgroundColor:[UIColor whiteColor]];
    [newView setText:ntext];
    newView.frame = tvFrame;    
    [newView setScrollEnabled:NO];
    [self.notificationScrollView addSubview:newView];
     notificationCnt++;
    NSLog(@"*********UITextView has been added");
}

- (IBAction)didTouchSendNotificationButton:(id)sender
{
    //dismiss keyboard
    [self touchesBegan:sender withEvent:nil];
    
    //"collect" all relevant data
    /* set flags */
    hasEnNotificationText = false;
    hasOtherLangNotificationText = false;
    ttlIsValid = false;
    
    /* create containers */
    notificationTextArr = [[ NSMutableArray alloc] init];
    customAttributesDictionary = [[ NSMutableDictionary alloc] init];
    richAudioUrlArray = [[NSMutableArray alloc] init];
    
    //set default english message
    if ([self textFieldIsValid:(self.notificationEnTextField.text)]){
        NSString* tEn;
        tEn = self.notificationEnTextField.text;
        //insert into the array text and lang
//        [notificationTextArr addObject:([[QNSNotificationText alloc] initWithLang:(@"en") andText:(self.notificationEnTextField.text)])];
        [notificationTextArr addObject:([[QNSNotificationText alloc] initWithLang:(@"en") andText:(tEn)])];
        hasEnNotificationText = true;
    } else {
        
        //Create UIAlertView alert
        alert = [[UIAlertView alloc] initWithTitle:@"Error" message:@"At least one of the messages should be sent in english" delegate:self cancelButtonTitle:@"Cancel" otherButtonTitles: nil];
        [alert show];
        NSLog(@"At least one of the messages should be sent in english");
    }
    
    //set other lang message
    if ([self textFieldIsValid:(self.notificationLangTextField.text)] && otherLang ){
        NSString* tLang;
        tLang = self.notificationLangTextField.text;
//        [notificationTextArr addObject:([[QNSNotificationText alloc] initWithLang:(otherLang) andText:(self.notificationLangTextField.text)])];
        [notificationTextArr addObject:([[QNSNotificationText alloc] initWithLang:(otherLang) andText:(tLang)])];
        hasOtherLangNotificationText = true;
    } else {
        NSLog(@"no other lang notification has set...");
    }
    
    //ttl
    nttl = [[self.ttlTextField text] intValue];
    if((nttl > TTL_MIN) && (nttl < TTL_MAX)){
        ttlIsValid = true;
    } else {
        NSString *ttlErrReport = [NSString stringWithFormat: @"ttl range is %hu - %hu. %hu is invalid", TTL_MIN, TTL_MAX, nttl];
        alert = [[UIAlertView alloc] initWithTitle:@"Error" message:ttlErrReport delegate:self cancelButtonTitle:@"Cancel" otherButtonTitles: nil];
        [alert show];
    }
    
    //set audio
    if (self.audioSwitch.on == true && ([self textFieldIsValid:(self.audioTextField.text)]))
    {
        NSLog(@"inserting %@ into the array", self.audioTextField.text);
        QNSRichAudioUrl* richAudioUrlObj = [[QNSRichAudioUrl alloc] initRichAudioUrlWithLang:(@"en") andUrl:(self.audioTextField.text)];
        [richAudioUrlArray addObject:richAudioUrlObj];
    } else {
        NSLog(@"No audio url");
    }
    
    //set icon
    if (self.iconSwitch.on == true && ([self textFieldIsValid:(self.iconTextField.text)]))
    {
        richIconUrl = self.iconTextField.text;
    }
    else {
        NSLog(@"No icon url");
    }
    //set color
    [customAttributesDictionary setValue:color forKey:@"color"];
    
    if (((hasEnNotificationText || hasOtherLangNotificationText)) && ttlIsValid && (messageType != UNSET))
    {
        notification = [[ QNSNotification alloc] initWithMessageId:(-1) messageType:messageType deviceId:device_id deviceName:device_name appId:app_id appName:appName sender:nsender customAttributes:customAttributesDictionary notificationText:notificationTextArr richIconUrl:richIconUrl richAudioUrl:richAudioUrlArray richIconObjectPath:(@"rich/Icon/Object/Path") richAudioObjectPath:@"rich/Audio/Object/Path" controlPanelServiceObjectPath:controlPanelServiceObjectPath];
        
        NSLog(@"NotificationParams: messageType:%u device_id:%@ device_name:%@ app_id:%@ appName:%@ nsender:%@ richIconUrl:%@ controlPanelServiceObjectPath%@" ,messageType, device_id, device_name, app_id, appName, nsender,richIconUrl, controlPanelServiceObjectPath);
        [self printNotificationTextArr:notificationTextArr];
        
        //call send
        NSLog(@"Calling Send");
        bool status1 = [nSender send:(notification) :(nttl)];
        if (status1) {
            NSLog(@"Send has failed");
        }
        //TODO: clear all fields //Ask Igal
        [self producerPostSendView];
    } else {
        NSLog(@"check your iput: EnNotificationText=%u, OtherLangNotificationText=%u, ttlIsValid=%u hasMessageType=%u",hasEnNotificationText, hasOtherLangNotificationText, ttlIsValid, messageType);
    }
}

//clear the app Name input text and set color to gray
- (IBAction)appNameDidBegin:(id)sender {
    [sender setText:nil];
    [sender setTextColor:[UIColor blackColor]];
}

//if app Name is valid-update  appName 
- (IBAction)appNameDidEndEditing:(id)sender {
    //appNameTextField is not empty/nil
    if([self textFieldIsValid:(self.appNameTextField.text)]){
        appName = self.appNameTextField.text;
        hasAppName = true;
    }
    else {
        appName = defaultAppName;
        self.appNameTextField.text = defaultAppNameTextLabel; //set the ui default caption
        hasAppName = false;
    }
    [self.appNameTextField setTextColor:[UIColor grayColor]];
    NSLog(@"appNameDidEndEditing: appName is %@",appName);
}

- (IBAction)didChangeAudioSwitchValue:(id)sender {
        self.audioTextField.alpha = self.audioSwitch.on;
}

- (IBAction)didChangeIconSwitchValue:(id)sender {
        self.iconTextField.alpha = self.iconSwitch.on;

}

#pragma mark-Delegate method
-(void)didSelectValue:(NSString *)value usingSegue:(NSString *)srcSegue
{
    //this method will be called by the segue destinationViewController and will attached the selected value
    NSLog(@" selected value is %@ from seg: %@", value,srcSegue);
    
    if (value) // not nil
    {
        if ([srcSegue isEqualToString:@"messageTypeSegue"]) {
            messageType =  [self convertMessageType:(value)];
            [self.messageTypeButton setTitle:value forState:(UIControlStateNormal)];
        } else  if ([srcSegue isEqualToString:@"colorSegue"]) {
            color = value;
            [self.colorButton setTitle:value forState:(UIControlStateNormal)];
        } else  if ([srcSegue isEqualToString:@"langSegue"]) {
            otherLang = [self convertToLangCode:(value)];
            self.notificationLangTextField.alpha = 1;
            [self.langButton setTitle:(value) forState:(UIControlStateNormal)];
        } else if ([srcSegue isEqualToString:@"consumerLangSegue"]) {
            consumerLang = [self convertToLangCode:(value)];
            [self.consumerLangButton setTitle:(value) forState:(UIControlStateNormal)];
            
        }
//( [[segue identifier] isEqualToString:@"consumerLangSegue)"])
    } else {
        NSLog(@"Segue returned value is nil");
    }
}


- (void)showQNSNotification:(QNSNotification*)qnsNotification
{
    //show QNSNotification on self.notificationScrollView
    NSLog(@"**************GOT NEW MESSAGE");
    NSString* nstr = @"";
    NSString* lang;
    bool matchLangFlag = false;
    
    //show notification only if (appName is DISPLAY_ALL) || (received app name matches appName)
    if ( (([appName isEqualToString:defaultAppName]) || ([[qnsNotification getAppName] isEqualToString:appName]))) {
        
        //        nstr = [nstr stringByAppendingString:@"AppId:"];
        //        if ([qnsNotification getAppId]) {
        //            nstr = [nstr stringByAppendingString:([qnsNotification getAppId])];
        //        }
        //        nstr = ([qnsNotification getAppId]) ? [nstr stringByAppendingString:([qnsNotification getAppId])] : @"";
        
        //
        //        nstr = [nstr stringByAppendingString:@" AppName:"];
        //        if ([qnsNotification getAppId]) {
        //            nstr = [nstr stringByAppendingString:([qnsNotification getAppName])];
        //        }
        //
        //        nstr = [nstr stringByAppendingString:@" DeviceId:"];
        //        if ([qnsNotification getDeviceId]) {
        //            nstr = [nstr stringByAppendingString:([qnsNotification getDeviceId])];
        //        }
        //
        //        nstr = [nstr stringByAppendingString:@" DeviceName:"];
        //        if ([qnsNotification getDeviceName]) {
        //            nstr = [nstr stringByAppendingString:([qnsNotification getDeviceName])];
        //        }
        //
        //        nstr = [nstr stringByAppendingString:@" MessageId:"];
        //        nstr = [nstr stringByAppendingString:([[NSNumber numberWithInt:([qnsNotification getMessageId]) ] stringValue])];
        //
        //        nstr = [nstr stringByAppendingString:@" Sender:"];
        //        if ([qnsNotification getSenderBusName]) {
        //            nstr = [nstr stringByAppendingString:([qnsNotification getSenderBusName])];
        //        }
        //
        //        nstr = [nstr stringByAppendingString:@" CPSObj:"];
        //        if ([qnsNotification getControlPanelServiceObjectPath]) {
        //            nstr = [nstr stringByAppendingString:([qnsNotification getControlPanelServiceObjectPath])];
        //        }
        //
        //        nstr = [nstr stringByAppendingString:@" Icon:"];
        //        if ([qnsNotification getRichIconUrl]) {
        //            nstr = [nstr stringByAppendingString:([qnsNotification getRichIconUrl])];
        //        }
        
        
        ///////////////////
        //        [qnsNotification getText];
        //        [qnsNotification getRichAudioUrl];
        //        [qnsNotification getCustomAttributes];
        //
        //
        //        nstr = [nstr stringByAppendingString:@" MessageType:"];
        //        if ([qnsNotification getMessageType]) {
        
        NSLog(@"getMessageType: %@",   [QNSNotificationEnums qnsNMessageTypeToString:([qnsNotification getMessageType])]);
        nstr = [nstr stringByAppendingString:([QNSNotificationEnums qnsNMessageTypeToString:([qnsNotification getMessageType])])];
        nstr = [nstr stringByAppendingFormat:@": "];
        
        ////        }
        
        //
        //    NSString *m;
        //    NSString *n;
        //    NSLog(@"printing notificationTextArr ");
        //        NSMutableArray *tmp = [[NSMutableArray alloc] init];
        //        tmp = [qnsNotification getText];
        //    for (QNSNotificationText *nt in ([qnsNotification getText])) {
        for (QNSNotificationText *nt in qnsNotification.qnsntArr) {
            
            //        m = [nt getLanguage];
            //        NSLog(@"lang: %@, txt: %@",m,n);
            //        n = [nt getText];
            //        NSLog(@"lang: %@, txt: %@",m,n);
            
            lang = [nt getLanguage];
            if (([lang isEqualToString:(consumerLang)]) || (consumerLang == nil))
            {
                //        nstr = [nstr stringByAppendingString:@" Lang:"];
                //        nstr = [nstr stringByAppendingString:[nt getLanguage]];
                nstr = [nstr stringByAppendingString:(lang)];
                nstr = [nstr stringByAppendingFormat:@": "];
                //        nstr = [nstr stringByAppendingString:@" Text:"];
                nstr = [nstr stringByAppendingString:[nt getText]];
                nstr = [nstr stringByAppendingFormat:@" "];
                matchLangFlag = true;
            }
            
        }
        
        NSLog(@"*** %@", nstr);
        //[self.notificationScrollView setBackgroundColor:[UIColor grayColor]];
        
        if (matchLangFlag) {
            dispatch_async(dispatch_get_main_queue(), ^{
                [self addUITextViewToScrollView:nstr];
            });
        }
        
        
        //        [self performSelectorOnMainThread:@selector(addUITextViewToScrollView) withObject:nil waitUntilDone:YES];
        
        
        //        [myTextView setText:@"Hello"];Y
        //        [myTextView performSelectorOnMainThread:@selector(setText:) withObject:@"Hello" waitUntilDone:YES ];
        //        [self.notificationTextView performSelectorOnMainThread:@selector(setText:) withObject:nstr waitUntilDone:YES];
        
        
        //    customAttributes:(NSMutableDictionary *) customAttributes
        //    richAudioUrl:(NSMutableArray *) richAudioUrl
        
        //    NSLog(@"nstr:%@",nstr);
        
        //[self.notificationTextView performSelectorOnMainThread:@selector(setText:) withObject:nstr waitUntilDone:YES];
    } else if (!matchLangFlag) {
        NSLog(@"The received message lang does not match the cunsumer lang settings");
    } else {
        NSLog(@"got a signal from app that is not is my list !(DISPLAY_ALL || appName)");
        NSLog(@"appName= %@, senderAppName = %@", appName,[qnsNotification getAppName]);
    }//app name
}

#pragma mark-Built In methods
-(void)prepareForSegue:(UIStoryboardSegue *)segue sender:(id)sender
{
    vc = [segue destinationViewController];
    //send the relevant array per segue
    if ([[segue identifier] isEqualToString:@"messageTypeSegue"]) {
        // Get reference to the destination view controller
        vc.values = self.messageTypeArray;
    } else  if ([[segue identifier] isEqualToString:@"colorSegue"]) {
        vc.values = self.colorArray;
    } else  if (([[segue identifier] isEqualToString:@"langSegue"]) || ([[segue identifier] isEqualToString:@"consumerLangSegue"])) {
        vc.values = self.langArray;
    }
    //save the current segue identifier
    vc.srcSegue = [segue identifier];
    //set the segue destination delegatet o self
    vc.delegate = self;
}

//set dismiss keyboard for each UITextField
- (void)touchesBegan:(NSSet *)touches withEvent:(UIEvent *)event {
    for (UIView *aSubview in [self.view subviews]) {
        if ([aSubview isKindOfClass:[UITextField class]])
        {
            [(UITextField *)aSubview resignFirstResponder];
        }
    }
}

#pragma mark-Util methods
- (void)startProducer
{   
    NSLog(@"calling %@", NSStringFromSelector(_cmd));
    /* Set application name */
    [self setApplicationName];
    
    /* prepare containers for QNSNotification Object */
    self.messageTypeArray = [[NSMutableArray alloc] initWithObjects:@"INFO", @"WARNING",@"EMERGENCY",nil];
    self.colorArray = [[NSMutableArray alloc] initWithObjects:@"Red",@"Green",@"Blue", nil ];
    prodService =  [[QNSNotificationService alloc] init];

    /* Set UI */
    [self producerFirstLaunchView];

    /* Set Logger */
    [self setLogger:prodService];
    
    /* Create a bus is not exists */
    //TODO-is this case possible?
//    if (!isConsumerOn || (self.busAttachment == nil)) {
    if (!isConsumerOn) {
        NSLog(@"create a bus for producer");
        qnsNSSUtil = [[QNSNotificationServiceSampleUtil alloc] init];
        self.busAttachment = [qnsNSSUtil prepareBusAttachment:myLogger];
        if (self.busAttachment == NULL) {
            NSLog(@"something went wrong on prepareAJNBusAttachment");
            exit(1);
        } else {
            NSLog(@"prepareAJNBusAttachment returned OK");
        }
    } else {
        NSLog(@"Consumer is on - using an existed bus ");
    }
    
    /* preparePropertyStore */
    NSLog(@"preparePropertyStore");
    qnsPropertyStoreImpl = [[QNSPropertyStoreImpl alloc] init]; //TODO do we need that?
    qnsPropertyStoreImpl = [qnsNSSUtil preparePropertyStoreWithAppId:([NSString stringWithUTF8String:APP_ID]) AppName:appName deviceID:(@"ProducerBasic") deviceName:(@"ProducerBasicDeviceName")];
    
    /* prepareQNSBusListener */
    qnsNotificationBusListener = [[QNSNotificationBusListener alloc] init];
    
    /* prepareAboutService */
    NSLog(@"prepareAboutService");
    //status = NotificationServiceSampleUtil::prepareAboutService(bus, propertyStoreImpl, busListener, SERVICE_PORT);
    status = [qnsNSSUtil prepareAboutService:(self.busAttachment) :(qnsPropertyStoreImpl) :(qnsNotificationBusListener) :(SERVICE_PORT)];
    if (status != ER_OK) {
        NSLog(@"Could not register bus object.");
        exit(1);
    }
    
    /* call "initSend" */
    NSLog(@"startSend");
    nSender = [prodService startSend:self.busAttachment :qnsPropertyStoreImpl];
    if (!nSender) {
        NSLog(@"Could not initialize Sender - exiting application");
        exit(1);
    } else {
        NSLog(@"initialize Sender successfully");
    }
    
    /* aboutServiceAnnounce */
    NSLog(@"aboutServiceAnnounce");
    status = [qnsNSSUtil aboutServiceAnnounce];
    if (status != ER_OK) {
        NSLog(@"Could not announce.");
        exit(1);
    }
    
    /* set isProducerOn flag */
    isProducerOn = true;
}

- (void)stopProducer
{
    /* Clean Producer UI */
    [self showProducerElements:(false)];
    
    if (prodService)
    {
        [prodService shutdownSender];
        prodService = nil;
    }
    
    /* if this is the only service running */
    if (!isConsumerOn)
    {
        //#ifdef USE_SAMPLE_LOGGER
        if (myLogger)
//            delete myLogger;
            myLogger = nil;
        //#endif
        self.busAttachment = NULL;
    }
    
    /* set isProducerOn flag */
    isProducerOn = false;
    
        //TO DO -release Tali?
    //containers, flags
    //qnsNSSUtil
    //qnsPropertyStoreImpl
    //nSender
    //aboutServiceDestory ? 
    
}
- (void)startConsumer
{
    
    NSLog(@"calling %@", NSStringFromSelector(_cmd));
    /* Set application name */
    [self setApplicationName];
    
    //TODO NSString* listOfApps; //TODO use the appName
    
    /* prepare containers for QNSNotification Object */
    NSLog(@"create conService");
    // Initialize Service object and send it Notification Receiver object
    conService = [[QNSNotificationService alloc] init];
 
    //TODO
//    //set Daemon passowrd only for bundled app
//#ifdef QCC_USING_BD
//    PasswordManager::SetCredentials("ALLJOYN_PIN_KEYX", "000000");
//#endif
    
    /* Set Logger */
    [self setLogger:conService];
    
    NSLog(@"create Receiver");
    Receiver = [[QNSNotificationReceiverImpl alloc] init];
    Receiver.ndelegate = self; //TODO move to a different scop
    // Set the list of applications this receiver should receive notifications from
    //[Receiver setApplications:(listOfApps)]; //TODO
    
    /* Set UI */
    [self showConsumerElements:(true)];
    
    /* Create a bus is not exists */
    //TODO-is this case possible?
    //    if (!isProducerOn || (self.busAttachment == nil)) {
    if (!isProducerOn) {
        NSLog(@"create a bus for Consumer");
        qnsNSSUtil = [[QNSNotificationServiceSampleUtil alloc] init];
        self.busAttachment = [qnsNSSUtil prepareBusAttachment:([conService getLogger])];
                
        if (self.busAttachment == NULL) {
            NSLog(@"something went wrong on prepareAJNBusAttachment");
            exit(1);
        } else {
            NSLog(@"prepareAJNBusAttachment returned OK");
        }
    } else {
        NSLog(@"Producer is on - using an existed bus ");
    }
    
    /* call "initReceive" */
    NSLog(@"calling startReceive");
    status = [conService startReceive:self.busAttachment :Receiver];
    if (status != ER_OK) {
        NSLog(@"Could not initialize receiver.");
        exit(1);
    }
    
    /* call addSessionlessMatch */
    NSLog(@"calling addSessionlessMatch");
    //convert AJNBusAttachment to ajn::BussAttachment
    status = [qnsNSSUtil addSessionlessMatch:self.busAttachment];
    if (status != ER_OK) {
        NSLog(@"Could not add sessionless match." );
        exit(1);
    }
    
    NSLog(@"Waiting for notifications.");
    
    /* set isProducerOn flag */
    isConsumerOn = true;
}

- (void)stopConsumer
{

    /* Clean Consumer UI */
    [self showConsumerElements:(false)];
    
    if (conService)
    {
        [conService shutdownReceiver];
        conService = nil;
    }
    
    /* if this is the only service running */
    if (!isProducerOn)
    {
        //#ifdef USE_SAMPLE_LOGGER
        if (myLogger)
            delete myLogger;
        //#endif
        self.busAttachment = nil;
    }
    
    /* set isConsumerOn flag */
    isConsumerOn = false;
       
    //TO DO -release Tali?
    //Receiver
    //qnsNSSUtil
    
}

- (void)showProducerElements:(BOOL) pFlag
{
    //0 - not visable
    //1 - visable
    self.notificationEnTextField.alpha = pFlag;
    self.defaultLangLabel.alpha = pFlag;
//    self.notificationLangTextField.alpha = pFlag;
    self.notificationLangTextField.alpha = 0;
    self.ttlLabel.alpha = pFlag;
    self.ttlTextField.alpha = pFlag;
    self.audioLabel.alpha = pFlag;
    self.audioSwitch.alpha = pFlag;
    self.iconLabel.alpha = pFlag;
    self.iconSwitch.alpha = pFlag;
    self.sendNotificationButton.alpha = pFlag;
    self.messageTypeLabel.alpha  = pFlag;
    self.messageTypeButton.alpha = pFlag;
    self.colorButton.alpha = pFlag;
    self.audioTextField.alpha = false;
    self.iconTextField.alpha = false;
    
    //change visability mode of langButton
    //only if requst is on OR request is off and consumer is off
//    if ((pFlag) || (!pFlag && !isConsumerOn)) {
        self.langButton.alpha = pFlag;
//    }
}

- (void)showConsumerElements:(BOOL) pFlag
{
    //set consumer off:
    if (!pFlag) {
        //clear scrollview
        for (UIView *nsview in [self.notificationScrollView subviews]) {
            if([nsview isKindOfClass:[UITextView class]])
                [nsview removeFromSuperview];
        }
        
        //set notification counter to zero (affects scrollview new notification position)
        notificationCnt =0;
        
        //clear consumer selection
        consumerLang = nil;
        
        //set Button title to default
        [self.consumerLangButton setTitle:(defaultConsumerButtonLabel) forState:(UIControlStateNormal)];
    }
    self.notificationScrollView.alpha = pFlag;
    self.consumerLangButton.alpha = pFlag;
    //change visability mode of langButton
    //only if requst is on OR request is off and producer is off
//    if ((pFlag) || (!pFlag && !isProducerOn)) {
//        self.langButton.alpha = pFlag;
//    }
}
//enum convertMessageType
- (QNSNotificationMessageType)convertMessageType:(NSString*) tMsgType
{
    if ([tMsgType isEqualToString:@"INFO"]) {
        return INFO;
    } else if ([tMsgType isEqualToString:@"WARNING"]){
        return WARNING;
    } else if ([tMsgType isEqualToString:@"EMERGENCY"]){
        return EMERGENCY;
    } else
        return UNSET;
}

- (NSString*)convertToLangCode:(NSString*)value
{
    if ([value isEqualToString:@"English"]) {
        return @"en";
    } else if ([value isEqualToString:@"Hebrew"]) {
        return @"he";
    } else if ([value isEqualToString:@"Russian"]) {
        return @"ru";
    }
    return nil;
}

- (NSString*)revertLangCode:(NSString*)code
{
    if ([code isEqualToString:@"en"]) {
        return @"English";
    } else if ([code isEqualToString:@"he"]) {
        return @"Hebrew";
    } else if ([code isEqualToString:@"ru"]) {
        return @"Russian";
    }
    return nil;
}


//print NotificationTextArr
- (void)printNotificationTextArr:(NSMutableArray *) arr
{
    NSString *l;
    NSString *t;
    NSLog(@"printing notificationTextArr ");
    for (QNSNotificationText *nt in arr) {
        l = [nt getLanguage];
        t = [nt getText];
        //NSLog(@"index: %lu, lang: %s, txt: %s", (unsigned long)[arr indexOfObject:nt],l,t);
        NSLog(@"lang: %@, txt: %@",l,t);
    }
}

//cehck is string is empty or nil
- (bool)textFieldIsValid:(NSString *) txt
{
    return (!([txt isEqualToString:(@"")]) && txt != nil);
}


- (void)producerFirstLaunchView
{
    [self showProducerElements: true];
    [self.appNameTextField setTextColor:[UIColor grayColor]];
    self.ttlTextField.text = defaultTTL;
    [self.ttlTextField setKeyboardType:UIKeyboardTypeNumberPad];
    self.audioSwitch.on = false;
    self.iconSwitch.on = false;
    messageType = [self convertMessageType:(defaultMessageType)];
}

- (void)producerPostSendView
{
    self.notificationEnTextField.text = nil;
    self.notificationLangTextField.text = nil;
    self.iconTextField.text = nil;
    self.audioTextField.text = nil;
    //self.appNameTextField.text save perv selection
    //lang field-save perv selection
    //color save perv selection
    self.ttlTextField.text = defaultTTL;
    if (self.iconSwitch.on)
        self.iconSwitch.on = false;
    if (self.audioSwitch.on)
        self.audioSwitch.on = false;
    [self.messageTypeButton setTitle:defaultMessageType forState:(UIControlStateNormal)];

    messageType = [self convertMessageType:(defaultMessageType)];


    //clear TextFields:
//    for (UIView *aSubview in [self.view subviews]) {
//        if ([aSubview isKindOfClass:[UITextField class]])
//            [(UITextField *)aSubview setText:nil];
//    }

    //clear sent parameters:
    [notificationTextArr removeAllObjects];
}
        
/*
 * set the Producer/Consumer layout
 */
- (void)setControllersUI
{
    CGRect notificationFrame = self.notificationScrollView.frame;
    CGRect consumerLangButtonFrame = self.consumerLangButton.frame;
    notificationFrame.origin.y = 240; //in a producer/+consumer state    
    //if only consumer
    if ((isConsumerOn) && (!isProducerOn)) {
        notificationFrame.origin.y = 40;
    }
    consumerLangButtonFrame.origin.y = (notificationFrame.origin.y + notificationFrame.size.height + 5);
    self.notificationScrollView.frame = notificationFrame;
    self.consumerLangButton.frame = consumerLangButtonFrame;
    
    [self.notificationScrollView setScrollEnabled:YES];
    self.notificationScrollView.contentSize = CGSizeMake(270,500);
    [self.notificationScrollView setBackgroundColor:([UIColor lightGrayColor])];
}

- (void)setLogger:(QNSNotificationService*) qnsNotificationService
{
    //#ifdef USE_SAMPLE_LOGGER
    /* Optionally implement your own logger and instantiate it here */
    if (!(myLogger))
    {
        myLogger = new SampleLogger();
    }
    qnsNotificationService.notificationServiceHandler->setLogger(myLogger);
    // change loglevel to debug:
    qnsNotificationService.notificationServiceHandler->getLogger()->setLogLevel(ajn::services::Log::LEVEL_DEBUG);
    //#endif
}

- (void)setApplicationName
{
    if (!hasAppName)
    {
        appName = defaultAppName; //displayAll
        hasAppName = true;
    }
    NSLog(@"appName: %@",appName);
}

@end
