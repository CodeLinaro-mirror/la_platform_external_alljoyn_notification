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
//#import "SampleLogger.h"
#import "BusAttachment.h"
#import "PickerViewController.h"
#import "QNSNotificationText.h"
#import "QNSNotificationService.h"  //Must?
#import "QNSNotificationReceiverImpl.h"
//#import "QNSNotificationServiceSampleUtil.h"
#import "QNSNotification.h"
#import "QNSNotificationReceiver.h"
#import "QNSNotificationReceiverImpl.h"
#import "QASPropertyStoreImpl.h"
#import "QNSPasswordManager.h"

#import "QAPCommonBusListener.h"
#import "AJNBusAttachment.h"
#import "AJNAuthenticationListener.h"
#import "AJNMessageArgument.h"
#import "AJNVersion.h"
#import "QASAboutServiceApi.h"
#import "GenericLoggerHandlerImpl.h"
#import "QASProperty.h"
#import "QNSConvertUtil.h"

#define APP_NAME @"testappName"
#define APP_ID @"2826752ae35c416a82bcef272c55eace"
#define DEVICE_ID @"ProducerBasic"
#define DEVICE_NAME @"ProducerBasicDeviceName"
#define DEFAULT_LANG @"en"
#define SERVICE_PORT 900

static const uint16_t TTL_MIN = 30;
static const uint16_t TTL_MAX = 43200;


//__autoreleasing id<QNSNotificationReceiver>* Receiver;

@interface ViewController ()
{
    //Consumer
    QNSNotificationService* conService;
    QNSNotificationReceiverImpl* Receiver;
    /* prepare containers for QNSNotification Object */
    NSMutableArray* messageTypeArray;
    NSMutableArray* colorArray;
    NSMutableArray*langArray;
}

//- (void)printNotificationTextArr:(NSMutableArray *) arr;
//- (void)showProducerElements:(BOOL) pFlag;
//- (void)showConsumerElements:(BOOL) pFlag;
//- (bool)textFieldIsValid:(NSString *) txt;
//- (NSString*)convertToLangCode:(NSString*)value;
//- (NSString*)revertLangCode:(NSString*)code;
//- (void)showQNSNotification:(QNSNotification *)qnsNotification;
//- (void)addUITextViewToScrollView:(NSString*)ntext;



//About
//@property (nonatomic) ajn::BusAttachment* busAttachment;
@property (nonatomic) AJNBusAttachment* busAttachment;
@property QASAboutServiceApi* aboutService;

@end

@implementation ViewController

PickerViewController *vc;
QNSNotificationReceiverImpl *qnrImpl; //TODO do we need that?


//Producer
QNSNotificationSender* Sender;
QNSNotification* notification;
QNSNotificationService* prodService;
//QNSNotificationServiceSampleUtil* qnsNSSUtil;
QAPCommonBusListener* commonBusListener;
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
NSString* nsender = @"iosTestApp";
NSString* controlPanelServiceObjectPath = @"c/p/s/ObjectPath";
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

//SampleLogger* myLogger;
QASPropertyStoreImpl* qasPropertyStoreImpl;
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
    langArray = [[NSMutableArray alloc] initWithObjects:@"English",@"Hebrew",@"Russian",nil];
    messageTypeArray = [[NSMutableArray alloc]initWithObjects:@"INFO", @"WARNING",@"EMERGENCY",nil];
    colorArray = [[NSMutableArray alloc] initWithObjects:@"Red",@"Green",@"Blue", nil ];
    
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
    //    NSLog(@"selectedSegmentIndex is %ld", (long)self.appModeSegmentController.selectedSegmentIndex);
    
    switch (appMode) {
        case 0: //producer
            if (isProducerOn) {
                [self stopProducer];
            }
            else {
                [self startProducer];
            }
            break;
        case 1:
            if (isConsumerOn) {
                [self stopConsumer];
            } else {
                [self startConsumer];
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
    //    NSLog(@"*********UITextView has been added");
}

- (IBAction)didTouchSendNotificationButton:(id)sender
{
    //dismiss keyboard
    [self touchesBegan:sender withEvent:nil];
    
    //build notification object
    
    /* set flags */
    hasEnNotificationText = false;
    hasOtherLangNotificationText = false;
    ttlIsValid = false;
    
    /* create containers */
    notificationTextArr = [[ NSMutableArray alloc] init];
    customAttributesDictionary = [[ NSMutableDictionary alloc] init];
    richAudioUrlArray = [[NSMutableArray alloc] init];
    
    //set enNotificationText
    if ([self textFieldIsValid:(self.notificationEnTextField.text)]){
        NSString* enNotificationText;
        enNotificationText = self.notificationEnTextField.text;
        //insert into the array text and lang
        //        [notificationTextArr addObject:([[QNSNotificationText alloc] initWithLang:(@"en") andText:(self.notificationEnTextField.text)])];
        [notificationTextArr addObject:([[QNSNotificationText alloc] initWithLang:(@"en") andText:(enNotificationText)])];
        hasEnNotificationText = true;
    } else {
        //Create UIAlertView alert
        alert = [[UIAlertView alloc] initWithTitle:@"Error" message:@"At least one of the messages should be sent in english" delegate:self cancelButtonTitle:@"Cancel" otherButtonTitles: nil];
        [alert show];
    }
    
    //set other lang message
    if ([self textFieldIsValid:(self.notificationLangTextField.text)] && otherLang ){
        NSString* langNotificationText;
        langNotificationText = self.notificationLangTextField.text;
        //        [notificationTextArr addObject:([[QNSNotificationText alloc] initWithLang:(otherLang) andText:(self.notificationLangTextField.text)])];
        [notificationTextArr addObject:([[QNSNotificationText alloc] initWithLang:(otherLang) andText:(langNotificationText)])];
        hasOtherLangNotificationText = true;
    }
    
    //set ttl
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
    }
    
    //set icon
    if (self.iconSwitch.on == true && ([self textFieldIsValid:(self.iconTextField.text)]))
    {
        richIconUrl = self.iconTextField.text;
    }
 
    //set color
    [customAttributesDictionary setValue:color forKey:@"color"];
    
    //set the Notification object
    if (((hasEnNotificationText || hasOtherLangNotificationText)) && ttlIsValid && (messageType != UNSET))
    {
        notification = [[ QNSNotification alloc] initWithMessageId:(-1) messageType:messageType deviceId:device_id deviceName:device_name appId:app_id appName:appName sender:nsender customAttributes:customAttributesDictionary notificationText:notificationTextArr richIconUrl:richIconUrl richAudioUrl:richAudioUrlArray richIconObjectPath:(@"rich/Icon/Object/Path") richAudioObjectPath:@"rich/Audio/Object/Path" controlPanelServiceObjectPath:controlPanelServiceObjectPath];
        
        NSLog(@"NotificationObj:\n messageType:%u\n device_id:%@\n device_name:%@\n app_id:%@\n appName:%@\n nsender:%@\n richIconUrl:%@\n controlPanelServiceObjectPath%@\n" ,messageType, device_id, device_name, app_id, appName, nsender,richIconUrl, controlPanelServiceObjectPath);
        [self printNotificationTextArr:notificationTextArr];
        
        //call send
        NSLog(@"[%@] [%@] Calling Send", [[self class] description], NSStringFromSelector(_cmd));
        bool status1 = [Sender send:(notification) :(nttl)];
        if (status1) {
            NSLog(@"[%@] [%@] Send has failed", [[self class] description], NSStringFromSelector(_cmd));
        }
        
        [self producerPostSendView];
    } else {
        NSLog(@"[%@] [%@] Check your iput: EnNotificationText=%u, OtherLangNotificationText=%u, ttlIsValid=%u hasMessageType=%u", [[self class] description], NSStringFromSelector(_cmd),hasEnNotificationText, hasOtherLangNotificationText, ttlIsValid, messageType);
    }
} /* didTouchSendNotificationButton */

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
        NSLog(@"[%@] [%@] The received message lang does not match the cunsumer lang settings", [[self class] description], NSStringFromSelector(_cmd));
    } else {
        NSLog(@"[%@] [%@] got a signal from app that is not is my list !(DISPLAY_ALL || appName), appName=%@, senderAppName=%@", [[self class] description], NSStringFromSelector(_cmd),appName,[qnsNotification getAppName]);
    }//app name
}

#pragma mark-Built In methods
-(void)prepareForSegue:(UIStoryboardSegue *)segue sender:(id)sender
{
    vc = [segue destinationViewController];
    //send the relevant array per segue
    if ([[segue identifier] isEqualToString:@"messageTypeSegue"]) {
        // Get reference to the destination view controller
        vc.values = messageTypeArray;
    } else  if ([[segue identifier] isEqualToString:@"colorSegue"]) {
        vc.values = colorArray;
    } else  if (([[segue identifier] isEqualToString:@"langSegue"]) || ([[segue identifier] isEqualToString:@"consumerLangSegue"])) {
        vc.values = langArray;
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
    NSLog(@"[%@] [%@]----------START", [[self class] description], NSStringFromSelector(_cmd));

    /* Set application name */
    [self setApplicationName];
    
    /* Initialize a QNSNotificationService object */
    prodService =  [[QNSNotificationService alloc] init];
    
    /* Set UI */
    [self producerFirstLaunchView];
    
    status = [QNSPasswordManager SetCredentialsWithAuthMechanism:(@"ALLJOYN_PIN_KEYX") andPassword:(@"000000")];
    
    if (status != ER_OK) {
           NSLog(@"[%@] [%@] Failed to SetCredentials", [[self class] description], NSStringFromSelector(_cmd));
    }
    
    /* Set Logger */
    //    GenericLoggerHandlerImpl* myLogger = [[GenericLoggerHandlerImpl alloc] init];
    //    [prodService setLogger:myLogger];
    
    /* Create a bus is not exists */
    if (self.busAttachment == nil)
    {
        NSLog(@"[%@] [%@] create a bus", [[self class] description], NSStringFromSelector(_cmd));

        self.busAttachment = [self prepareBusAttachment:nil];
        
        if (self.busAttachment == nil)
        {
            NSLog(@"[%@] [%@] Could not initialize BusAttachment.", [[self class] description], NSStringFromSelector(_cmd));

            [self stopProducer];
            exit(1);
        }
    } else {
        NSLog(@"[%@] [%@] Bus already exist - using the existed one.", [[self class] description], NSStringFromSelector(_cmd));
    }
    
    /* preparePropertyStore */ //TODO dalit
    NSMutableDictionary* propertyStoreData = [[NSMutableDictionary alloc] init];
    status = [self preparePropertyStoreData:&propertyStoreData withAppId:APP_ID andAppName:APP_NAME andDeviceId:DEVICE_ID andDeviceName:DEVICE_NAME andDefaultLanguage:DEFAULT_LANG];
    if (status != ER_OK) {
        NSLog(@"[%@] [%@] Could not fill PropertyStore.", [[self class] description], NSStringFromSelector(_cmd));

        [self stopProducer];
        exit(1);
    }

    qasPropertyStoreImpl = [[QASPropertyStoreImpl alloc] initWithData:&propertyStoreData];

    /* set port */
    NSLog(@"[%@] [%@] using port %u.", [[self class] description], NSStringFromSelector(_cmd),SERVICE_PORT);
    
    /* prepareQNSBusListener */
    commonBusListener = [[QAPCommonBusListener alloc] init];
    if (commonBusListener) {
        [self.busAttachment registerBusListener:commonBusListener];
    }
    
    /* prepareAboutService */
    status = [self prepareAboutServiceWithBus:self.busAttachment andAboutPropertyStore:qasPropertyStoreImpl andBusListener:commonBusListener andServicePort:SERVICE_PORT];
    if (status != ER_OK) {
        NSLog(@"[%@] [%@] Could not register bus object.", [[self class] description], NSStringFromSelector(_cmd));

        exit(1);
    }
    
//    /* initSend */
    Sender = [prodService startSendWithBus:self.busAttachment andPropertyStore:qasPropertyStoreImpl];
    if (!Sender) {
        NSLog(@"[%@] [%@] Could not initialize Sender - exiting application.", [[self class] description], NSStringFromSelector(_cmd));
        exit(1);
    }
    
    /* aboutServiceAnnounce */
    status = [self aboutServiceAnnounce];
    if (status != ER_OK) {
        NSLog(@"[%@] [%@] Could not announce.", [[self class] description], NSStringFromSelector(_cmd));
        exit(1);
    }
    
    /* set isProducerOn flag */
    isProducerOn = true;
    //    [data removeAllObjects];
    //    data = nil;
    NSLog(@"[%@] [%@]----------END", [[self class] description], NSStringFromSelector(_cmd));

} /* startProducer */


-(AJNBusAttachment*)prepareBusAttachment:(id<AJNAuthenticationListener>) authListener
{
    AJNBusAttachment* bus = [[AJNBusAttachment alloc] initWithApplicationName:@"CommonServiceApp" allowRemoteMessages:true];
    
    /* Start the BusAttachment */
    QStatus pStatus = [bus start];
    if (status != ER_OK) {
        NSLog(@"start failed");
        [bus destroy];
        return nil;
    }
    
    /* Connect to the daemon using address provided*/
    pStatus = [bus connectWithArguments:nil];
    if (status != ER_OK) {
        [bus destroy];
        return nil;
    }
    
    if (authListener) {
        pStatus = [bus enablePeerSecurity:@"ALLJOYN_PIN_KEYX ALLJOYN_SRP_KEYX" authenticationListener:authListener];
        if (status != ER_OK) {
            [bus destroy];
            return nil;
        }
    }
    return bus;
}

-(QStatus)prepareAboutServiceWithBus:(AJNBusAttachment*) bus andAboutPropertyStore:(QASPropertyStoreImpl*) propertyStore andBusListener:(QAPCommonBusListener*) busListener andServicePort:(AJNSessionPort) port
{
    if (!bus)
        return ER_BAD_ARG_1;
    
    if (!propertyStore)
        return ER_BAD_ARG_2;
    
    if (!busListener)
        return ER_BAD_ARG_3;
    
    NSLog(@"[%@] [%@] Create aboutServiceApi.", [[self class] description], NSStringFromSelector(_cmd));
    self.aboutService = [QASAboutServiceApi sharedInstance];
    
    [self.aboutService startWithBus:bus andPropertyStore:propertyStore];
    
    if (!self.aboutService)
        return ER_BUS_NOT_ALLOWED;
    
    [busListener setSessionPort:port];
    [bus registerBusListener:busListener]; //TODO *busListener?
    
    
    AJNSessionOptions* opt = [[AJNSessionOptions alloc ] initWithTrafficType:(kAJNTrafficMessages) supportsMultipoint:(false) proximity:(kAJNProximityAny) transportMask:(kAJNTransportMaskAny)];
    QStatus aboutStatus = [bus bindSessionOnPort:SERVICE_PORT withOptions:opt withDelegate:busListener];
    if (aboutStatus == ER_ALLJOYN_BINDSESSIONPORT_REPLY_ALREADY_EXISTS)
        NSLog(@"bind status [ER_ALLJOYN_BINDSESSIONPORT_REPLY_ALREADY_EXISTS]");
    if (aboutStatus != ER_OK)
        return aboutStatus;
    return [self.aboutService registerPort:(SERVICE_PORT)];
}


-(QStatus)aboutServiceAnnounce
{
    if (!self.aboutService)
        return ER_BUS_NOT_ALLOWED;
    return ([self.aboutService announce]);
}

-(AJNMessageArgument*)setAJNMsgArgValueWithString:(NSString*) value
{
    AJNMessageArgument* ajnMsgArg;
    ajnMsgArg = [[AJNMessageArgument alloc] init];
    QStatus t_status;
    t_status = [ajnMsgArg setValue:@"s", value];
    if (t_status != ER_OK) {
        return nil;
    }
    [ajnMsgArg setOwnershipFlags:1 shouldApplyRecursively:true];
    [ajnMsgArg stabilize];
    return ajnMsgArg;
}

-(QStatus)preparePropertyStoreData:(NSMutableDictionary**) data withAppId:(NSString*) applicationId andAppName:(NSString*) applicationName andDeviceId:(NSString*) deviceId andDeviceName:(NSString*) deviceName andDefaultLanguage:(NSString*) defaultLang
{
    AJNMessageArgument* tajnMsgArg;
    QASProperty* qasProperty;
    NSString* keyName;
    NSMutableDictionary* propertyDict = [[NSMutableDictionary alloc] init];
    tajnMsgArg = [[AJNMessageArgument alloc] init];
    
    //"DefaultLanguage"
    keyName = @"DefaultLanguage";
    propertyDict = [NSMutableDictionary dictionary];
    tajnMsgArg = [self setAJNMsgArgValueWithString:defaultLang];
    if (tajnMsgArg != nil) {
        qasProperty = [[QASProperty alloc] initWithKeyName:(keyName) andKeyValue:(tajnMsgArg) isPublic:true isWritable:true isAnnouncable:true];
        [propertyDict setValue:qasProperty forKey:@""];
        [*data setValue:propertyDict forKey:keyName];
    }
    
    //"DeviceName"
    keyName = @"DeviceName";
    propertyDict = [NSMutableDictionary dictionary];
    tajnMsgArg = [self setAJNMsgArgValueWithString:deviceName];
//    tajnMsgArg = [self setAJNMsgArgValueWithString:@"Screen2.1"];

    if (tajnMsgArg != nil) {
        qasProperty = [[QASProperty alloc] initWithKeyName:(keyName) andKeyValue:(tajnMsgArg) isPublic:true isWritable:true isAnnouncable:true];
        [propertyDict setValue:qasProperty forKey:@""];
        [*data setValue:propertyDict forKey:keyName];
    }
    
    
    //"DeviceId"
    keyName = @"DeviceId";
    propertyDict = [NSMutableDictionary dictionary];
    tajnMsgArg = [self setAJNMsgArgValueWithString:deviceId];
//    tajnMsgArg = [self setAJNMsgArgValueWithString:@"1231232145667745675477"];
    if (tajnMsgArg != nil) {
        qasProperty = [[QASProperty alloc] initWithKeyName:(keyName) andKeyValue:(tajnMsgArg) isPublic:true isWritable:false isAnnouncable:true];
        [propertyDict setValue:qasProperty forKey:@""];
        [*data setValue:propertyDict forKey:keyName];
    }
    
    //"Description"
    keyName = @"Description";
    propertyDict = [NSMutableDictionary dictionary];
    tajnMsgArg = [self setAJNMsgArgValueWithString:@"This is the best screen"];
    if (tajnMsgArg != nil) {
        qasProperty = [[QASProperty alloc] initWithKeyName:(keyName) andKeyValue:(tajnMsgArg) isPublic:true isWritable:false isAnnouncable:false];
        [propertyDict setValue:qasProperty forKey:@""];
        [*data setValue:propertyDict forKey:keyName];
    }

    //"AppId"
    keyName = @"AppId";
    propertyDict = [NSMutableDictionary dictionary];
    tajnMsgArg = [self createAJNMsgArgByteArrayWithString:applicationId];
    if (tajnMsgArg != nil) {
        qasProperty = [[QASProperty alloc] initWithKeyName:(keyName) andKeyValue:(tajnMsgArg) isPublic:true isWritable:false isAnnouncable:true];
    [propertyDict setValue:qasProperty forKey:@""];
        [*data setValue:propertyDict forKey:keyName];
    }

    //"AppName"
    keyName = @"AppName";
    propertyDict = [NSMutableDictionary dictionary];
//    tajnMsgArg = [self setAJNMsgArgValueWithString:@"AboutConfig-default"];
    tajnMsgArg = [self setAJNMsgArgValueWithString:applicationName];
    if (tajnMsgArg != nil) {
        qasProperty = [[QASProperty alloc] initWithKeyName:(keyName) andKeyValue:(tajnMsgArg) isPublic:true isWritable:false isAnnouncable:true];
        [propertyDict setValue:qasProperty forKey:@""];
    }
    
    //"AppName" EN
    tajnMsgArg = [self setAJNMsgArgValueWithString:@"AboutConfig-EN"];
    if (tajnMsgArg != nil) {
    qasProperty = [[QASProperty alloc] initWithKeyName:(keyName) andKeyValue:(tajnMsgArg) isPublic:true isWritable:false isAnnouncable:true];
    [propertyDict setValue:qasProperty forKey:@"en"];
    }
    
    if (propertyDict != nil) {
    [*data setValue:propertyDict forKey:keyName];
    }
    
    //"Manufacturer"
    keyName = @"Manufacturer";
    propertyDict = [NSMutableDictionary dictionary];
    tajnMsgArg = [self setAJNMsgArgValueWithString:@"Company"];
    if (tajnMsgArg != nil) {
        qasProperty = [[QASProperty alloc] initWithKeyName:(keyName) andKeyValue:(tajnMsgArg) isPublic:true isWritable:false isAnnouncable:true];//TODO -set back isAnnouncable
    [propertyDict setValue:qasProperty forKey:@""];
    [*data setValue:propertyDict forKey:keyName];
    }
  
    //"ModelNumber"
    keyName = @"ModelNumber";
    propertyDict = [NSMutableDictionary dictionary];
    tajnMsgArg = [self setAJNMsgArgValueWithString:@"Wxfy388i" ];
    if (tajnMsgArg != nil) {
        qasProperty = [[QASProperty alloc] initWithKeyName:(keyName) andKeyValue:(tajnMsgArg) isPublic:true isWritable:false isAnnouncable:true];//TODO -set back isAnnouncable
        [propertyDict setValue:qasProperty forKey:@""];
        [*data setValue:propertyDict forKey:keyName];
    }
    
    //"SupportedLanguages"
    keyName = @"SupportedLanguages";
    propertyDict = [NSMutableDictionary dictionary];
    NSArray* langArr = @[@"en", @"sp", @"ru"];
    tajnMsgArg = [self createAJNMsgArgStringArray:langArr];
    if (tajnMsgArg != nil) {
        qasProperty = [[QASProperty alloc] initWithKeyName:(keyName) andKeyValue:(tajnMsgArg) isPublic:true isWritable:false isAnnouncable:true];
        [propertyDict setValue:qasProperty forKey:@""];
        [*data setValue:propertyDict forKey:keyName];
    }
   
    //"DateOfManufacture"
    //
    keyName = @"DateOfManufacture";
    propertyDict = [NSMutableDictionary dictionary];
    tajnMsgArg = [self setAJNMsgArgValueWithString:@"10/1/2199"];
    if (tajnMsgArg != nil) {
        qasProperty = [[QASProperty alloc] initWithKeyName:(keyName) andKeyValue:(tajnMsgArg) isPublic:true isWritable:false isAnnouncable:false];
        [propertyDict setValue:qasProperty forKey:@""];
        [*data setValue:propertyDict forKey:keyName];
    }

    //"SoftwareVersion"
    //
    keyName = @"SoftwareVersion";
    propertyDict = [NSMutableDictionary dictionary];
    tajnMsgArg = [self setAJNMsgArgValueWithString:@"12.20.44 build 44454" ];
    if (tajnMsgArg != nil) {
    qasProperty = [[QASProperty alloc] initWithKeyName:(keyName) andKeyValue:(tajnMsgArg) isPublic:true isWritable:false isAnnouncable:false];
    [propertyDict setValue:qasProperty forKey:@""];
        [*data setValue:propertyDict forKey:keyName];
    }
    
    //"AJSoftwareVersion"
    keyName = @"AJSoftwareVersion";
    propertyDict = [NSMutableDictionary dictionary];
//    NSString* verInfo = [AJNVersion versionInformation];
    tajnMsgArg = [self setAJNMsgArgValueWithString:@"v3.3.2"];
    if (tajnMsgArg != nil) {
        qasProperty = [[QASProperty alloc] initWithKeyName:(keyName) andKeyValue:(tajnMsgArg) isPublic:true isWritable:false isAnnouncable:false];
        [propertyDict setValue:qasProperty forKey:@""];
        [*data setValue:propertyDict forKey:keyName];
    }
    
    //"HardwareVersion"
    keyName = @"HardwareVersion";
    propertyDict = [NSMutableDictionary dictionary];
    tajnMsgArg = [self setAJNMsgArgValueWithString:@"355.499. b" ];
    if (tajnMsgArg != nil) {
        qasProperty = [[QASProperty alloc] initWithKeyName:(keyName) andKeyValue:(tajnMsgArg) isPublic:true isWritable:false isAnnouncable:false];
        [propertyDict setValue:qasProperty forKey:@""];
        [*data setValue:propertyDict forKey:keyName];
    }
   
    //"SupportUrl"
    keyName = @"SupportUrl";
    propertyDict = [NSMutableDictionary dictionary];
    tajnMsgArg = [self setAJNMsgArgValueWithString:@"http://www.alljoyn.org" ];
    if (tajnMsgArg != nil) {
        qasProperty = [[QASProperty alloc] initWithKeyName:(keyName) andKeyValue:(tajnMsgArg) isPublic:true isWritable:false isAnnouncable:false];
        [propertyDict setValue:qasProperty forKey:@""];
        [*data setValue:propertyDict forKey:keyName];
    }

    if ([*data count] == 0)
        return ER_FAIL;
    
    return ER_OK;
}
- (void)stopProducer
{
    /* Clean Producer UI */
    [self showProducerElements:(false)];
    
    [prodService shutdownSender];
    
    if (Sender) {
        Sender = nil;
        //delete Sender;
        //Sender = 0;
    }
    
    //    [qnsNSSUtil aboutServiceDestroy:self.busAttachment :commonBusListener ];
    
    if (qasPropertyStoreImpl)
    {
        qasPropertyStoreImpl = nil;
        //delete (propertyStoreImpl);
        //propertyStoreImpl = 0;
    }
    
    isProducerOn = false;
}


- (void)startConsumer
{
    NSLog(@"[%@] [%@]----------START", [[self class] description], NSStringFromSelector(_cmd));
    /* Set application name */
    [self setApplicationName];
    
    /* prepare containers for QNSNotification Object */
    // Initialize Service object and send it Notification Receiver object
    conService = [QNSNotificationService sharedInstance];
    
    /* Set Credentials */
    [QNSPasswordManager SetCredentialsWithAuthMechanism:(@"ALLJOYN_PIN_KEYX") andPassword:(@"000000")];
    
    /* Set Logger */
    // change loglevel to debug:
    // prodService->getLogger()->setLogLevel(Log::LEVEL_DEBUG);
    
    /* Create a bus is not exists */
    if (self.busAttachment == nil) {
        /* Create a bus for Consumer */
        self.busAttachment = [self prepareBusAttachment:nil];
    }
    if (self.busAttachment == nil) {
        NSLog(@"Could not initialize BusAttachment.");
        exit(1);
    }
    
    // Create a Receiver delegate
    Receiver = [[QNSNotificationReceiverImpl alloc] init];
    Receiver.ndelegate = self;
    

    // call "initReceive"
    status = [conService startReceive:self.busAttachment withReceiver:Receiver];
    if (status != ER_OK) {
        NSLog(@"Could not initialize receiver.");
        exit(1);
    }
    
 // call addSessionlessMatch
 //    status = [qnsNSSUtil addSessionlessMatch:self.busAttachment];
 if (status != ER_OK) {
 NSLog(@"Could not add sessionless match." );
 exit(1);
 }
  // Set UI
 [self showConsumerElements:(true)];
 
 NSLog(@"Waiting for notifications.");
 
 // set isProducerOn flag
 isConsumerOn = true;

NSLog(@"[%@] [%@]----------END", [[self class] description], NSStringFromSelector(_cmd));
}

- (void)stopConsumer
{
    NSLog(@"[%@] [%@]----------START", [[self class] description], NSStringFromSelector(_cmd));    
    /* Clean Consumer UI */
    [self showConsumerElements:(false)];
    
    [self consumerCleanup];
    
    /* set isConsumerOn flag */
    isConsumerOn = false;
    
    //TO DO -release Tali?
    //Receiver
    //qnsNSSUtil
    NSLog(@"[%@] [%@]----------END", [[self class] description], NSStringFromSelector(_cmd));

}

- (void)producerCleanup
{
    if (prodService)
        [prodService shutdown];
    //#ifdef USE_SAMPLE_LOGGER
    //    if (myLogger)
    //        myLogger = nil;
    //#endif
    
    if (Sender)
        Sender = nil;
    if (self.busAttachment && commonBusListener)
        //        [qnsNSSUtil aboutServiceDestroy:self.busAttachment :commonBusListener ];
        if (commonBusListener)
            commonBusListener = nil;
    if (qasPropertyStoreImpl)
        qasPropertyStoreImpl = nil;
    
    /* if this is the only service running */
    if (!isConsumerOn)
    {
        //#ifdef USE_SAMPLE_LOGGER
        //        if (myLogger)
        //            myLogger = nil;
        //#endif
        
        if (self.busAttachment)
            self.busAttachment = nil;
    }
    
}

- (void)consumerCleanup
{
    //    if (conService)
    //        [conService shutdown];
    if (conService)
    {
        [conService shutdownReceiver];
        conService = nil;
    }
    if (Receiver)
        Receiver = nil;
    
    /* if this is the only service running */
    if (!isProducerOn)
    {
        //#ifdef USE_SAMPLE_LOGGER
        //        if (myLogger)
        //            myLogger = nil;
        //#endif
        
        if (self.busAttachment)
            self.busAttachment = nil;
    }
    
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

- (void)setApplicationName
{
    if (!hasAppName)
    {
        appName = defaultAppName; //displayAll
        hasAppName = true;
    }
}



#pragma mark *** AJNMessageArg helpers ***
-(void)HexStringToBytes:(const qcc::String&) hex  outBytes:(uint8_t*) outBytes len:(size_t) len
{
    unsigned char achar, bchar;
    for (size_t i = 0; i < len; i++) {
        
        achar = [self HexToChar:(hex[i * 2])];
        bchar = [self HexToChar:(hex[i * 2 + 1])];
        outBytes[i] = ((achar << 4) | bchar);
    }
}


-(char)HexToChar:(char) c
{
    if ('0' <= c && c <= '9') {
        return c - '0';
    } else if ('a' <= c && c <= 'f') {
        return c + 10 - 'a';
    } else if ('A' <= c && c <= 'F') {
        return c + 10 - 'A';
    }
    
    return -1;
}

-(AJNMessageArgument*)createAJNMsgArgByteArrayWithString:(NSString*) uuidString
{
    uuidString = @"D081132A9A0A4FCCA6693A9AFC63688C";
    
    if ([uuidString length] == 0)
    {
        // generate a uuid string
        uuidString = [[NSUUID UUID] UUIDString];
    }
    
//    NSLog(@"[%@] [%@] UUID:%@", [[self class] description], NSStringFromSelector(_cmd),uuidString);
    
    uint8_t bArray[16];
    size_t len = sizeof(bArray) / sizeof(*bArray);
    const qcc::String hex = [QNSConvertUtil convertNSStringToConstChar:uuidString];
    
    uint8_t AppId[16];
    [self HexStringToBytes:hex outBytes:AppId len:16];
    
    ajn::MsgArg* tmpMsgArg = new ajn::MsgArg();
    QStatus status = tmpMsgArg->Set("ay",len, AppId);
    
    if (status != ER_OK) {
        NSLog(@"[%@] [%@] Failed to Set MsgArg", [[self class] description], NSStringFromSelector(_cmd));
        return nil;
    }
    
    AJNMessageArgument* baMsgArg = [[AJNMessageArgument alloc] initWithHandle:tmpMsgArg shouldDeleteHandleOnDealloc:true];
    [baMsgArg setOwnershipFlags:2 shouldApplyRecursively:true];
    [baMsgArg stabilize];
    
    return baMsgArg;
}

-(AJNMessageArgument*)createAJNMsgArgStringArray:(NSArray*) languages
{
    NSInteger languagesSize;
    
    if ( languages == nil)
    {
        return nil;
    }
    
    languagesSize = [languages count];
    if (languagesSize <= 0) {
        return nil;
    }
    
    char** languagesArr;
    
    languagesArr = (char **)malloc(sizeof(*languagesArr) * (languagesSize + 1));
    
    int cnt = 0;
    for (NSString* lang in languages)
    {
        if (![lang isEqualToString:@"nil"]) {
            languagesArr[cnt] = strdup([lang UTF8String]);
            cnt++;
        }
    }
    languagesArr[cnt] = NULL;
    
    ajn::MsgArg* tmpMsgArg = new ajn::MsgArg();
    QStatus status = tmpMsgArg->Set("as",(size_t)languagesSize, languagesArr);
    if (status != ER_OK) {
        NSLog(@"[%@] [%@] Failed to Set MsgArg", [[self class] description], NSStringFromSelector(_cmd));
        return nil;
    }
    
    AJNMessageArgument* langMsgArg = [[AJNMessageArgument alloc] initWithHandle:tmpMsgArg shouldDeleteHandleOnDealloc:true];
    [langMsgArg setOwnershipFlags:2 shouldApplyRecursively:true];
    [langMsgArg stabilize];
    return langMsgArg;
}


-(BOOL)shouldAutorotate{
    return YES;
}

/* limit app rotation to portrait */
-(NSInteger)supportedInterfaceOrientations{

//    UIInterfaceOrientationMaskLandscape; //24
//    UIInterfaceOrientationMaskLandscapeLeft; //16
//    UIInterfaceOrientationMaskLandscapeRight;// 8
//    UIInterfaceOrientationMaskPortrait; //2
    return UIInterfaceOrientationMaskPortrait;
}
@end
