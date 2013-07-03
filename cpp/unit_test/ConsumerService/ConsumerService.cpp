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
#include <alljoyn/notification/NotificationServiceFactory.h>
#include <alljoyn/notification/NotificationService.h>
#include <alljoyn/notification/GenericLogger.h>
#include "../common/NotificationReceiverTestImpl.h"

#ifdef USE_SAMPLE_LOGGER
#include "../common/SampleLogger.h"
#endif

using namespace std;

NotificationService* conService;
NotificationReceiverTestImpl* Receiver;


#ifdef USE_SAMPLE_LOGGER
SampleLogger* myLogger;
#endif

void signal_callback_handler(int signum)
{
    // clean up
    if (conService)
        conService->shutdown();
    if (Receiver)
        delete Receiver;
#ifdef USE_SAMPLE_LOGGER
    if (myLogger)
        delete myLogger;
#endif
    cout << "Goodbye!" << endl;

    exit(signum);
}

int main()
{
    string listOfApps;
    string input;

    // Allow CTRL+C to end application
    signal(SIGINT, signal_callback_handler);

    cout << "Begin Consumer Application. (Press CTRL+C to end application)" << endl;
    cout << "Enter in a list of app names (separated by ';') you would like to receive notifications from." << endl;
    cout << "Empty list means all app names." << endl;
    getline(cin, listOfApps);

    // Initialize Service object and send it Notification Receiver object
    conService = NotificationServiceFactory::createService();

#ifdef USE_SAMPLE_LOGGER
    /* Optionally implement your own logger and instantiate it here */
    myLogger = new SampleLogger();
    conService->setLogger(myLogger);
#endif
    // change loglevel to debug:
    //conService->getLogger()->setLogLevel(Log::LEVEL_DEBUG);

    conService->setLogLevel(Log::LEVEL_DEBUG);

    Receiver = new NotificationReceiverTestImpl();

    // Set the list of applications this receiver should receive notifications from
    Receiver->setApplications(listOfApps);
    if (!conService->initReceive(Receiver)) {
        cout << "Could not initialize receiver." << endl;
        return 1;
    }

    cout << "Waiting for notifications." << endl;

    while (1) {
        sleep(1);
    }

    return 0;
}
