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
#include <sstream>
#include <cstdio>
#include <signal.h>
#include <alljoyn/notification/NotificationServiceFactory.h>
#include <alljoyn/notification/NotificationService.h>
#include <alljoyn/notification/NotificationSender.h>
#include <alljoyn/notification/NotificationEnums.h>
#include <alljoyn/notification/NotificationText.h>
#include <alljoyn/notification/RichAudioUrl.h>
#include <alljoyn/notification/GenericLogger.h>

#ifdef USE_SAMPLE_LOGGER
#include "../common/SampleLogger.h"
#endif

using namespace std;

enum states {
    BeginNewNotification,
    SetDeviceId,
    SetDeviceName,
    SetAppId,
    SetAppName,
    SetMsgType,
    CheckForNewMsg,
    SetMsgLang,
    SetMsgText,
    CheckForCustomAttributes,
    SetCustomKey,
    SetCustomVal,
    CheckForRichIconUrl,
    SetRichIconUrl,
    CheckForNewRichAudioUrl,
    SetRichAudioUrlLang,
    SetRichAudioUrlUrl,
    SetCpsObjectPath,
    SetTTL,
    SetSleepTime,
    EndNotification,
};

bool getInput(string& device_id, string& device_name, string& app_id, string& app_name, NotificationMessageType& messageType,
              vector<NotificationText>& vecMessages, map<string, string>& customAttributes, string& richIconUrl,
              vector<RichAudioUrl>& richAudioUrl, int& ttl, int& sleepTime, string& cpsObjectPath)
{
    int state = BeginNewNotification;
    string input;
    string tempLang = "";
    string tempText = "";
    string tempUrl = "";
    string tempKey;
    string defaultDeviceId = "defaultDeviceId";
    string defaultDeviceName = "defaultDeviceName";
    string defaultAppId = "2826752ae35c416a82bcef272c55eace";
    string defaultAppName = "defaultAppName";
    string defaultLang = "en";
    string defaultText = "Using the default text.";
    string defaultRichAudioUrl = "http://myRichContentAudioUrl.wv";
    string defaultRichIconUrl = "http://myRichContentIconUrl.jpg";
    int defaultTTL = 30;
    string defaultCpsObjectPath = "/ControlPanel/MyDevice/en/areYouSure";

    cout << "Enter in new notification info:" << endl;
    cout << "Enter in device id or press 'enter' to use default:" << endl;
    state = SetDeviceId;

    getline(cin, input);

    while (!cin.eof()) {
        switch (state) {

        case SetDeviceId:
            device_id = input.length() ? input : defaultDeviceId;
            cout << "Enter in device name or press 'enter' to use default:" << endl;
            state = SetDeviceName;
            break;

        case SetDeviceName:
            device_name = input.length() ? input : defaultDeviceName;
            cout << "Enter in application id or press 'enter' to use default:" << endl;
            state = SetAppId;
            break;

        case SetAppId:
            app_id = input.length() ? input : defaultAppId;
            cout << "Enter in application name or press 'enter' to use default:" << endl;
            state = SetAppName;
            break;

        case SetAppName:
            app_name = input.length() ? input : defaultAppName;
            cout << "Enter in message type (0,1,2) or press 'enter' to use default:" << endl;
            state = SetMsgType;
            break;

        case SetMsgType:
            // If atoi fails message type will hold a 0 which is fine in this case
            messageType = input.length() ? (NotificationMessageType)atoi(input.c_str()) : NotificationMessageType(INFO);
            // We require to send at least one message
            cout << "Enter in message language (ex: en_US) or press 'enter' to use default and move to message text:" << endl;
            state = SetMsgLang;
            break;

        case CheckForNewMsg:
            if (input.compare("y") == 0) {
                cout << "Enter in message language (ex: en_US) or press 'enter' to use default and move to message text:" << endl;
                state = SetMsgLang;
            } else {
                cout << "Do you want to enter a set of custom Attributes? (press 'y' for yes or anything else for no)" << endl;
                state = CheckForCustomAttributes;
            }
            break;

        case SetMsgLang:
            // Currently allowing an empty value for the language so no need to check the value
            tempLang = input.length() ? input : defaultLang;
            cout << "Enter in message text or press 'enter' to use default and move on to custom Attributes:" << endl;
            state = SetMsgText;
            break;

        case SetMsgText:
        {
            tempText = input.length() ? input : defaultText;
            // It is possible for both the language and text to be empty
            NotificationText textToSend(tempLang, tempText);
            vecMessages.push_back(textToSend);
            tempLang = "";
            tempText = "";
            cout << "Do you want to enter a new message? (press 'y' for yes or anything else for no)" << endl;
            state = CheckForNewMsg;
            break;
        }

        case CheckForCustomAttributes:
            if (input.compare("y") == 0) {
                cout << "Enter in custom attribute key or press 'enter' to continue:" << endl;
                state = SetCustomKey;
            } else {
                cout << "Do you want to enter a rich content icon url? (press 'y' for yes or anything else for no)" << endl;
                state = CheckForRichIconUrl;
            }
            break;

        case SetCustomKey:
            tempKey = input;
            cout << "Enter in custom attribute value or press 'enter' to continue:" << endl;
            state = SetCustomVal;
            break;

        case SetCustomVal:
            customAttributes[tempKey] = input;
            cout << "Do you want to enter another set of custom attributes? (press 'y' for yes or anything else for no)" << endl;
            state = CheckForCustomAttributes;
            break;

        case CheckForRichIconUrl:
            if (input.compare("y") == 0) {
                cout << "Enter in a url for rich icon or press 'enter' to use default:" << endl;
                state = SetRichIconUrl;
            } else {
                cout << "Do you want to enter rich audio content icon? (press 'y' for yes or anything else for no)" << endl;
                state = CheckForNewRichAudioUrl;
            }
            break;

        case SetRichIconUrl:
            richIconUrl = input.length() ? input : defaultRichIconUrl;
            cout << "Do you want to enter rich audio content? (press 'y' for yes or anything else for no)" << endl;
            state = CheckForNewRichAudioUrl;
            break;


        case CheckForNewRichAudioUrl:
            if (input.compare("y") == 0) {
                cout << "Enter in a language (ex: en_US) for the audio content or press 'enter' to use default and move to url text:" << endl;
                state = SetRichAudioUrlLang;
            } else {
                cout << "Enter in CPS object path or press 'enter' to use default:" << endl;
                state = SetCpsObjectPath;
            }
            break;

        case SetRichAudioUrlLang:
            // Currently allowing an empty value for the language so no need to check the value
            tempLang = input.length() ? input : defaultLang;
            cout << "Enter in a url for audio content or press 'enter' to use default and move on to set ttl:" << endl;
            state = SetRichAudioUrlUrl;
            break;

        case SetRichAudioUrlUrl:
        {
            tempUrl = input.length() ? input : defaultRichAudioUrl;
            // It is possible for both the language and text to be empty
            RichAudioUrl audioContent(tempLang, tempUrl);
            richAudioUrl.push_back(audioContent);
            tempLang = "";
            tempText = "";
            cout << "Do you want to enter another rich audio content? (press 'y' for yes or anything else for no)" << endl;
            state = CheckForNewRichAudioUrl;
            break;
        }

        case SetCpsObjectPath:
            cpsObjectPath = input.length() ? input : defaultCpsObjectPath;
            cout << "Enter in TTL of message in seconds or press 'enter' to use default:" << endl;
            state = SetTTL;
            break;

        case SetTTL:
            ttl = input.length() ? atoi(input.c_str()) : defaultTTL;
            cout << "Enter in sleep time between messages (in milliseconds) or press 'enter' to end notification:" << endl;
            state = SetSleepTime;
            break;

        case SetSleepTime:
            if (input.size() > 0) {
                sleepTime = (atoi(input.c_str()) / 1000);
            } else {
                sleepTime = 0;
            }
            return true;
        }
        getline(cin, input);
    }
    return false;
}

void signal_callback_handler(int signum)
{
    cout << "Program Finished" << endl;
    exit(signum);
}

int main()
{
    // Allow CTRL+C to end application
    signal(SIGINT, signal_callback_handler);

    // Initialize Service object
    NotificationService* prodService = NotificationServiceFactory::createService();

#ifdef USE_SAMPLE_LOGGER
    /* Optionally implement your own logger and instantiate it here */
    SampleLogger* myLogger = new SampleLogger();
    prodService->setLogger(myLogger);
#endif

    // change loglevel to debug:
    //prodService->getLogger()->setLogLevel(Log::LEVEL_DEBUG);

    cout << "Begin Producer Application. (Press CTRL+C to end application)" << endl;

    //Run in loop until press enter
    while (1) {
        string device_id, device_name;
        string app_id, app_name;
        string richIconUrl = "";
        string cpsObjectPath = "";
        NotificationMessageType messageType;
        vector<NotificationText> vecMessages;
        map<string, string> customAttributes;
        vector<RichAudioUrl> richAudioUrl;

        int ttl;
        int sleepTime;

        if (!getInput(device_id, device_name, app_id, app_name, messageType, vecMessages, customAttributes,
                      richIconUrl, richAudioUrl, ttl, sleepTime, cpsObjectPath))
            break;

        NotificationSender Sender;
        if (!prodService->initSend(Sender, device_id, device_name, app_id, app_name)) {
            cout << "Could not initialize the sender" << endl;
            continue;
        }
        if (!Sender->send(messageType, vecMessages, customAttributes, ttl, richAudioUrl, richIconUrl, cpsObjectPath)) {
            cout << "Could not send the message successfully" << endl;
            continue;
        }

        cout << "Notification sent " << endl;

        sleep(sleepTime);
    }

    cout << "Exiting the application deletes the bus connection." << endl;
    cout << "Waiting 10 seconds before exiting to allow the client to receive messages." << endl;
    sleep(10);

    //clean up
    prodService->shutdown();
#ifdef USE_SAMPLE_LOGGER
    if (myLogger)
        delete myLogger;
#endif
    cout << "Goodbye!" << endl;
    return 0;

}
