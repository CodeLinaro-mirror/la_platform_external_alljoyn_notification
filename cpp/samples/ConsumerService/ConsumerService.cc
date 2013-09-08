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
#include <signal.h>
#include <alljoyn/PasswordManager.h>
#include "alljoyn/notification/NotificationService.h"
#include "alljoyn/notification/GenericLogger.h"
#include "../common/NotificationReceiverTestImpl.h"
#include "../common/NotificationServiceSampleUtil.h"
#include "alljoyn/about/AnnouncementRegistrar.h"

#ifdef USE_SAMPLE_LOGGER
#include "../common/SampleLogger.h"
#endif

using namespace ajn;
using namespace services;

NotificationService* conService = 0;
NotificationReceiverTestImpl* Receiver = 0;
ajn::BusAttachment* busAttachment = 0;

#ifdef USE_SAMPLE_LOGGER
SampleLogger* myLogger;
#endif

void cleanup()
{
    if (conService)
        conService->shutdown();
    if (Receiver)
        delete Receiver;
    if (busAttachment)
        delete busAttachment;
#ifdef USE_SAMPLE_LOGGER
    if (myLogger)
        delete myLogger;
#endif
    std::cout << "Goodbye!" << std::endl;
}

void signal_callback_handler(int32_t signum)
{
    cleanup();
    exit(signum);
}

int main()
{
    std::string listOfApps;

    // Allow CTRL+C to end application
    signal(SIGINT, signal_callback_handler);

    std::cout << "Begin Consumer Application. (Press CTRL+C to end application)" << std::endl;
    std::cout << "Enter in a list of app names (separated by ';') you would like to receive notifications from." << std::endl;
    std::cout << "Empty list means all app names." << std::endl;
    std::getline(std::cin, listOfApps);

    // Initialize Service object and send it Notification Receiver object
    conService = NotificationService::getInstance();
//set Daemon passowrd only for bundled app
#ifdef QCC_USING_BD
    PasswordManager::SetCredentials("ALLJOYN_PIN_KEYX", "000000");
#endif

#ifdef USE_SAMPLE_LOGGER
    /* Optionally implement your own logger and instantiate it here */
    myLogger = new SampleLogger();
    conService->setLogger(myLogger);
#endif
    // change loglevel to debug:
    //conService->getLogger()->setLogLevel(Log::LEVEL_DEBUG);

    Receiver = new NotificationReceiverTestImpl();

    // Set the list of applications this receiver should receive notifications from
    Receiver->setApplications(listOfApps.c_str());

    busAttachment = NotificationServiceSampleUtil::prepareBusAttachment(conService->getLogger());
    if (busAttachment == NULL) {
        std::cout << "Could not initialize BusAttachment." << std::endl;
        cleanup();
        return 1;
    }
    QStatus status;

    status = conService->initReceive(busAttachment, Receiver);
    if (status != ER_OK) {
        std::cout << "Could not initialize receiver." << std::endl;
        cleanup();
        return 1;
    }

    status = NotificationServiceSampleUtil::addSessionlessMatch(busAttachment);
    if (status != ER_OK) {
        std::cout << "Could not add sessionless match." << std::endl;
        cleanup();
        return 1;
    }

    std::cout << "Waiting for notifications." << std::endl;

    while (1) {
        sleep(1);
    }

    return 0;
}
