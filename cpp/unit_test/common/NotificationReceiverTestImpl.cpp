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
#include "NotificationReceiverTestImpl.h"
#include <alljoyn/notification/NotificationText.h>
#include <alljoyn/notification/RichAudioUrl.h>
#include <iostream>
#include <sstream>
#include <algorithm>

using namespace std;

NotificationReceiverTestImpl::NotificationReceiverTestImpl() {

}

NotificationReceiverTestImpl::~NotificationReceiverTestImpl() {

}

void NotificationReceiverTestImpl::receive(Notification const& notification) {

    string appName = notification.getAppName();
    // If applications list is empty or the name exists in the filter list then print the notification
    if ((m_Applications.size() == 0) || (find(m_Applications.begin(), m_Applications.end(), appName) !=  m_Applications.end())) {
        cout << "*******************Begin New Message Received*********************" << endl;
        cout << "Message Id: " << notification.getMessageId() << endl;
        cout << "Device Id: " << notification.getDeviceId() << endl;
        cout << "Device Name: " << notification.getDeviceName() << endl;
        cout << "App Id: " << notification.getAppId() << endl;
        cout << "App Name: " << notification.getAppName() << endl;
        cout << "Sender Id: " << notification.getSender() << endl;
        cout << "Message Type " << notification.getMessageType() << " " << MessageTypeUtil::getMessageTypeString(notification.getMessageType()) << endl;

        // get vector of text messages and iterate through it
        vector<NotificationText> vecMessages = notification.getText();

        for (vector<NotificationText>::const_iterator vecMessage_it = vecMessages.begin(); vecMessage_it != vecMessages.end(); ++vecMessage_it) {
            cout << "Language: " << vecMessage_it->getLanguage() << "  Message: " << vecMessage_it->getText() << endl;
        }

        // Print out any other parameters sent in
        cout << "Other parameters included:" << endl;
        map<string, string> customAttributes = notification.getCustomAttributes();

        for (map<string, string>::const_iterator customAttributes_it = customAttributes.begin(); customAttributes_it != customAttributes.end(); ++customAttributes_it) {
            cout << customAttributes_it->first << '\t' << customAttributes_it->second << endl;
        }

        if (notification.getCpsObjectPath().length())
            cout << "CPS object path: " << notification.getCpsObjectPath() << endl;

        if (notification.getRichIconUrl().length())
            cout << "Rich Content Icon Url: " << notification.getRichIconUrl() << endl;

        // get vector of audio content and iterate through it
        vector<RichAudioUrl> richAudioUrl = notification.getRichAudioUrl();

        if (!richAudioUrl.empty()) {
            cout << "*******************Begin Rich Audio Content *********************" << endl;
            for (vector<RichAudioUrl>::const_iterator vecAudio_it = richAudioUrl.begin(); vecAudio_it != richAudioUrl.end(); ++vecAudio_it) {
                cout << "Language: " << vecAudio_it->getLanguage() << "  Audio Url: " << vecAudio_it->getUrl() << endl;
            }
            cout << "*******************End Rich Audio Content ********************" << endl << endl;

        }
        cout << "*******************End New Message Received*********************" << endl << endl;
    }
}

void NotificationReceiverTestImpl::setApplications(string const& listOfApps) {
    istringstream iss(listOfApps);
    string singleAppName;
    while (getline(iss, singleAppName, ';')) {
        m_Applications.push_back(singleAppName);
    }
}

