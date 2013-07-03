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

#include <iostream>
#include <alljoyn/notification/NotificationServiceFactory.h>
#include <alljoyn/notification/NotificationService.h>
#include <alljoyn/notification/NotificationSender.h>
#include <alljoyn/notification/NotificationText.h>
#include <alljoyn/notification/RichAudioUrl.h>
#include <alljoyn/notification/NotificationEnums.h>
#include <alljoyn/notification/GenericLogger.h>

using namespace std;

// Set application constants
#define DEVICE_NAME "testdeviceName"
#define DEVICE_ID "123456"
#define APP_NAME "testappName"
#define APP_ID "2826752ae35c416a82bcef272c55eace"
#define LANG1  "en" //until locale will be resolved
//#define LANG1  "en_US"
#define TEXT1 "Hello World"
#define LANG2  "es_SP"
#define TEXT2 "Hola Mundo"
#define KEY1 "On"
#define VAL1 "Hello"
#define KEY2 "Off"
#define VAL2 "Goodbye"
#define URL1 "http://url1.com"
#define URL2 "http://url2.com"

void exitApp(NotificationService* prodService)
{
    // Clean up
    prodService->shutdown();
    cout << "Goodbye!" << endl;
}

int main()
{
    bool success;

    // Initialize Service object and Sender Object
    NotificationService* prodService = NotificationServiceFactory::createService();
    NotificationSender Sender;

    success = prodService->initSend(Sender, DEVICE_ID, DEVICE_NAME, APP_ID, APP_NAME);
    if (!success) {
        cout << "Could not initialize Sender - exiting application" << endl;
        exitApp(prodService);
        return 1;
    }

    // Prepare message type
    NotificationMessageType messageType = INFO;

    // Prepare text object, set language and text, add notification to vector
    NotificationText textToSend1(LANG1, TEXT1);
    NotificationText textToSend2(LANG2, TEXT2);

    vector<NotificationText> vecMessages;
    vecMessages.push_back(textToSend1);
    vecMessages.push_back(textToSend2);

    // Add variable parameters
    map<string, string> customAttributes;
    customAttributes[KEY1] = VAL1;
    customAttributes[KEY2] = VAL2;

    //Prepare Rich Notification Content
    RichAudioUrl audio1(LANG1, URL1);
    RichAudioUrl audio2(LANG2, URL2);

    vector<RichAudioUrl> richAudioUrl;

    richAudioUrl.push_back(audio1);

    string cpsObjectPath = "/ControlPanel/MyDevice/en/areYouSure";

    // Send messages
    success = Sender->send(messageType, vecMessages, customAttributes, 7200, richAudioUrl, "", cpsObjectPath);
    if (!success) {
        cout << "Notification was not sent successfully - exiting application" << endl;
        exitApp(prodService);
        return 1;
    }

    cout << "Notification sent! " << endl;
    cout << "Exiting the application deletes the bus connection." << endl;
    cout << "Waiting 10 seconds before exiting to allow the client to receive the message." << endl;
    sleep(10);

    exitApp(prodService);

    return 0;
}
