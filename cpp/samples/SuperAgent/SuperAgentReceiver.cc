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
#include <algorithm>

#include <alljoyn/notification/NotificationText.h>

// FIXME - Samples should not use internal header files.
#include "../../src/NotificationConstants.h"
#include "../../src/PayloadAdapter.h"

#include "SuperAgentReceiver.h"


using namespace ajn;
using namespace services;
using namespace nsConsts;
using namespace qcc;

SuperAgentReceiver::SuperAgentReceiver() {

}

SuperAgentReceiver::~SuperAgentReceiver() {

}

void SuperAgentReceiver::receive(Notification const& notification) {

    qcc::String appName = notification.getAppName();
    // If applications list is empty or the name exists in the filter list then print the notification
    if ((m_Applications.size() == 0) || (find(m_Applications.begin(), m_Applications.end(), appName) !=  m_Applications.end())) {
        std::cout << "*******************Received New Message *********************" << std::endl;
        std::cout << "Notification Id " << notification.getMessageId() << " Received:" << std::endl;
        std::cout << "Application Friendly Name is " << notification.getAppName() << std::endl;
        std::cout << "*******************Passing on Received Notification*********************" << std::endl << std::endl;

        qcc::String appId;
        qcc::String appIdHex = notification.getAppId();
        static const char* const chars = "0123456789ABCDEF";
        uint32_t i;
        appId.reserve(appIdHex.size() / 2);
        for (i = 0; i < appIdHex.size(); i += 2) {
            char c = appIdHex[i];
            const char* p = std::lower_bound(chars, chars + 16, c);

            char b = appIdHex[i + 1];
            const char* q = std::lower_bound(chars, chars + 16, b);

            appId.push_back(((p - chars) << 4) | (q - chars));
        }

        PayloadAdapter::sendPayload(notification.getDeviceId(), notification.getDeviceName(),
                                    appId.c_str(), notification.getAppName(),
                                    notification.getMessageType(), notification.getText(),
                                    notification.getCustomAttributes(),
                                    TTL_MAX,
                                    notification.getRichAudioUrl(),
                                    notification.getRichIconUrl(),
                                    notification.getControlPanelServiceObjectPath(),
                                    notification.getMessageId());
    }
}

void SuperAgentReceiver::setApplications(qcc::String const& listOfApps) {
    std::stringstream iss(listOfApps.c_str());
    std::string singleAppName;
    while (getline(iss, singleAppName, ';')) {
        m_Applications.push_back(singleAppName.c_str());
    }
}

