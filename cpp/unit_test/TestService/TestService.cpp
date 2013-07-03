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

#include <signal.h>
#include <iostream>
#include <sstream>
#include <string>
#include <alljoyn/notification/NotificationServiceFactory.h>
#include <alljoyn/notification/NotificationService.h>
#include <alljoyn/notification/NotificationSender.h>
#include <alljoyn/notification/NotificationEnums.h>
#include <alljoyn/notification/NotificationText.h>
#include <alljoyn/notification/RichAudioUrl.h>
#include <alljoyn/notification/GenericLogger.h>
#include "../common/NotificationReceiverTestImpl.h"
#include "../common/SampleLogger.h"
#include "TestFunction.h"

using namespace std;
using namespace ajn;

// Global members
NotificationService* Service = 0;
NotificationSender Sender;
NotificationReceiverTestImpl* Receiver = 0;

SampleLogger* myLogger = 0;
BusAttachment* testBus = 0;
NotificationMessageType messageType =  UNSET;
vector<NotificationText> vecMessages;
vector<RichAudioUrl> richAudioUrl;
string richIconUrl = "";
string cpsObjectPath = "";
map<string, string> customAttributes;
bool didInitSend = false;
int ttl = 0;
int sleepTime;


void resetParams()
{
    customAttributes.clear();
    vecMessages.clear();
    richAudioUrl.clear();
    ttl = 0;
    messageType = UNSET;
}

/*
 * Begin Function functions
 */

bool createService(map<string, string>& params)
{
    // Initialize Service object and sent it Notification Receiver object
    Service = NotificationServiceFactory::createService();
    cout << "Service Created" << endl;
    return true;
}

bool initSend(map<string, string>& params)
{
    if (!Service->initSend(Sender, params["device_id"], params["device_name"],
                           params["app_id"], params["app_name"])) {
        cout << "Could not initialize the sender";
        return false;
    }
    didInitSend = true;
    cout << "Sender Initialized" << endl;
    return true;
}

bool send(map<string, string>& params)
{
    int type = atoi(params["type"].c_str());
    string typeString = static_cast<ostringstream*>(&(ostringstream() << type))->str();
    if (!(params["type"].compare(typeString) == 0)) {
        cout << "Could not send message: Message Type is not an integer value." << endl;
        return false;
    }

    messageType = (NotificationMessageType)atoi(params["type"].c_str());
    ttl = atoi(params["ttl"].c_str());

    if (!Sender->send(messageType, vecMessages, customAttributes, ttl, richAudioUrl, richIconUrl, cpsObjectPath)) {
        cout << "Could not send the message successfully";
        return false;
    }
    cout << "Notification Sent for message type " << messageType << " and ttl of "  << ttl << " seconds" << endl;
    resetParams();
    return true;
}

bool setMsg(map<string, string>& params)
{
    // Empty strings are valid input so we will not check it here
    NotificationText textToSend(params["lang"], params["text"]);
    vecMessages.push_back(textToSend);
    cout << "Message " << params["text"] << " set." << endl;
    return true;
}

bool setCustomAttributes(map<string, string>& params)
{
    // Empty strings are valid input, only check format was correct
    customAttributes[params["key"]] = params["value"];
    cout << "Set custom pair " << params["key"] << " : " << params["value"] << endl;
    return true;
}

bool setLogger(map<string, string>& params)
{
    Service->getLogger()->setLogLevel(Log::LEVEL_DEBUG);
    myLogger = new SampleLogger();
    Service->setLogger(myLogger);
    cout << "Logger Set" << endl;
    return true;
}

bool disableSuperAgent(map<string, string>& params)
{
    if (!Service->disableSuperAgent()) {
        cout << "Could not disable SuperAgent." << endl;
        return false;
    }
    cout << "SuperAgentMode disabled" << endl;
    return true;
}

bool initReceive(map<string, string>& params)
{
    // TO DO: should we check if this is 0 first or do we let it override?
    Receiver = new NotificationReceiverTestImpl();
    if (!Service->initReceive(Receiver)) {
        cout << "Could not initialize receiver." << endl;
        return false;
    }
    cout << "Receiver Initialized" << endl;
    return true;
}

bool setRichIconUrl(map<string, string>& params)
{
    // Empty strings are valid input so we will not check it here
    richIconUrl = params["url"];
    cout << "Icon Url " << params["url"] << " set." << endl;
    return true;
}

bool setRichAudioUrl(map<string, string>& params)
{
    // Empty strings are valid input so we will not check it here
    RichAudioUrl audioContent(params["lang"], params["url"]);
    richAudioUrl.push_back(audioContent);
    cout << "Audio Content " << params["url"] << " set." << endl;
    return true;
}

bool setCpsObjectPath(map<string, string>& params)
{
    // Empty strings are valid input so we will not check it here
    cpsObjectPath = params["path"];
    cout << "CPS Object Path " << params["path"] << " set." << endl;
    return true;
}

bool stopSender(map<string, string>& params)
{
    Service->stopSender();
    cout << "service sender stopped" << endl;
    return true;
}

bool shutdown(map<string, string>& params)
{
    // clean up
    if (Service) {
        Service->shutdown();
        Service = 0;
    }
    if (Receiver) {
        delete Receiver;
        Receiver = 0;
    }
    if (myLogger) {
        delete myLogger;
        myLogger = 0;
    }
    if (testBus) {
        delete testBus;
        testBus = 0;
    }
    didInitSend = false;
    resetParams();
    cout << "Application Shutdown!" << endl;
    return true;
}

bool stopReceiver(map<string, string>& params)
{
    Service->stopReceiver();
    cout << "service receiver stopped" << endl;
    return true;
}

bool deleteLastMsg(map<string, string>& params)
{
    NotificationMessageType deleteMessageType = (NotificationMessageType)atoi(params["type"].c_str());
    Sender->deleteLastMsg(deleteMessageType);
    cout << "Deleting last message of type " << params["type"] << endl;
    return true;
}

bool initBus(map<string, string>& params)
{
    if (!params.count("create")) { // then use this is a bus address
        Service->initBus(params["name"]);
    } else {
        cout << "inside initBus to create atachment" << endl;
        testBus = new BusAttachment(params["name"].c_str(), true);

        /* Start the BusAttachment */
        QStatus status = testBus->Start();
        if (status != ER_OK) {
            cout << "Could not start BusAttachment. Status: " <<  string(QCC_StatusText(status));
            return false;
        }

        /* Connect to the daemon using address provided*/
        status = testBus->Connect();

        if (status != ER_OK) {
            cout << "Could not connect BusAttachment. Status: " <<  string(QCC_StatusText(status));
            return false;
        }
        Service->initBus(testBus);
    }
    return true;
}

bool clearParams(map<string, string>& params)
{
    cout << "Clearing out message data. " << endl;
    resetParams();
    return true;
}

/*
 * Begin Utility Functions
 */
#define NUM_OF_FUNCTIONS 17

void checkNumFunctions(int*i)
{
    if (*i == NUM_OF_FUNCTIONS) {
        cout << "Max number of functions < " << NUM_OF_FUNCTIONS << "> reached.  Exiting application due to error." << endl;
        exit(0);
    }
}

void createListOfFunctions(TestFunction*testFunctions)
{
    // Use i so you can just keep using it for the array location
    int i = 0;

    // createService
    testFunctions[i].functionName  = "createservice";
    testFunctions[i].usage = testFunctions[i].functionName;
    testFunctions[i].activateTest = createService;

    i++;
    checkNumFunctions(&i);
    // initSend
    testFunctions[i].functionName  = "initsend";
    testFunctions[i].usage = testFunctions[i].functionName + " device_id=<id>&device_name=<name>&app_id=<id>&app_name=<app>";
    testFunctions[i].activateTest = initSend;
    testFunctions[i].requiredParams.push_back("device_id");
    testFunctions[i].requiredParams.push_back("device_name");
    testFunctions[i].requiredParams.push_back("app_id");
    testFunctions[i].requiredParams.push_back("app_name");
    testFunctions[i].requiredSteps.push_back("Service");

    i++;
    checkNumFunctions(&i);
    // send
    testFunctions[i].functionName  = "send";
    testFunctions[i].usage = testFunctions[i].functionName + " type=<0,1,2>&ttl=<ttl>";
    testFunctions[i].activateTest = send;
    testFunctions[i].requiredParams.push_back("type");
    testFunctions[i].requiredParams.push_back("ttl");
    testFunctions[i].requiredSteps.push_back("Service");
    testFunctions[i].requiredSteps.push_back("Sender");
    testFunctions[i].requiredSteps.push_back("messageType");
    testFunctions[i].requiredSteps.push_back("vecMessages");

    i++;
    checkNumFunctions(&i);
    // setMsg
    testFunctions[i].functionName  = "setmsg";
    testFunctions[i].usage = testFunctions[i].functionName + " text=<text>&lang=<lang>";
    testFunctions[i].activateTest = setMsg;
    testFunctions[i].requiredParams.push_back("text");
    testFunctions[i].requiredParams.push_back("lang");

    i++;
    checkNumFunctions(&i);
    // setCustomAttributes
    testFunctions[i].functionName  = "setcustomattributes";
    testFunctions[i].usage = testFunctions[i].functionName + " key=<key>&value=<value>";
    testFunctions[i].activateTest = setCustomAttributes;
    testFunctions[i].requiredParams.push_back("key");
    testFunctions[i].requiredParams.push_back("value");

    i++;
    checkNumFunctions(&i);
    // setLogger
    testFunctions[i].functionName  = "setlogger";
    testFunctions[i].usage = testFunctions[i].functionName;
    testFunctions[i].activateTest = setLogger;
    testFunctions[i].requiredSteps.push_back("Service");

    i++;
    checkNumFunctions(&i);
    // initReceive
    testFunctions[i].functionName  = "initreceive";
    testFunctions[i].usage = testFunctions[i].functionName;
    testFunctions[i].activateTest = initReceive;
    testFunctions[i].requiredSteps.push_back("Service");

    i++;
    checkNumFunctions(&i);
    // shutdown
    testFunctions[i].functionName  = "shutdown";
    testFunctions[i].usage = testFunctions[i].functionName;
    testFunctions[i].activateTest = shutdown;
    testFunctions[i].requiredSteps.push_back("Service");

    i++;
    checkNumFunctions(&i);
    // stopsender
    testFunctions[i].functionName  = "stopsender";
    testFunctions[i].usage = testFunctions[i].functionName;
    testFunctions[i].activateTest = stopSender;
    testFunctions[i].requiredSteps.push_back("Service");

    i++;
    checkNumFunctions(&i);
    // stopreceiver
    testFunctions[i].functionName  = "stopreceiver";
    testFunctions[i].usage = testFunctions[i].functionName;
    testFunctions[i].activateTest = stopReceiver;
    testFunctions[i].requiredSteps.push_back("Service");

    i++;
    checkNumFunctions(&i);
    // stopreceiver
    testFunctions[i].functionName  = "deletelastmsg";
    testFunctions[i].usage = testFunctions[i].functionName + " type=<0,1,2>";
    testFunctions[i].activateTest = deleteLastMsg;
    testFunctions[i].requiredSteps.push_back("Service");
    testFunctions[i].requiredSteps.push_back("Sender");
    testFunctions[i].requiredParams.push_back("type");

    i++;
    checkNumFunctions(&i);
    // initBus
    testFunctions[i].functionName  = "initbus";
    testFunctions[i].usage = testFunctions[i].functionName + " [name]=<unix:abstract=alljoyn>&[create]=<0,1>";
    testFunctions[i].activateTest = initBus;
    testFunctions[i].requiredSteps.push_back("Service");
    testFunctions[i].optionalParams.push_back("name");
    testFunctions[i].optionalParams.push_back("create");

    i++;
    checkNumFunctions(&i);
    // disableSuperAgent
    testFunctions[i].functionName  = "disablesuperagent";
    testFunctions[i].usage = testFunctions[i].functionName;
    testFunctions[i].activateTest = disableSuperAgent;
    testFunctions[i].requiredSteps.push_back("Service");

    i++;
    checkNumFunctions(&i);
    // clearParams
    testFunctions[i].functionName  = "clearparams";
    testFunctions[i].usage = testFunctions[i].functionName;
    testFunctions[i].activateTest = clearParams;

    i++;
    checkNumFunctions(&i);
    // setRichIconUrl
    testFunctions[i].functionName  = "setrichiconurl";
    testFunctions[i].usage = testFunctions[i].functionName + " url=<http://url>";
    testFunctions[i].requiredSteps.push_back("Service");
    testFunctions[i].requiredSteps.push_back("Sender");
    testFunctions[i].requiredParams.push_back("url");
    testFunctions[i].activateTest = setRichIconUrl;

    i++;
    checkNumFunctions(&i);
    // setRichAudioUrl
    testFunctions[i].functionName  = "setrichaudiourl";
    testFunctions[i].usage = testFunctions[i].functionName + " url=<http://url>&lang=<en_US>";
    testFunctions[i].requiredSteps.push_back("Service");
    testFunctions[i].requiredSteps.push_back("Sender");
    testFunctions[i].requiredParams.push_back("lang");
    testFunctions[i].requiredParams.push_back("url");
    testFunctions[i].activateTest = setRichAudioUrl;

    i++;
    checkNumFunctions(&i);
    // setCpsObjectPath
    testFunctions[i].functionName  = "setcpsobjectpath";
    testFunctions[i].usage = testFunctions[i].functionName + " path=<path>";
    testFunctions[i].requiredSteps.push_back("Service");
    testFunctions[i].requiredSteps.push_back("Sender");
    testFunctions[i].requiredParams.push_back("path");
    testFunctions[i].activateTest = setCpsObjectPath;

}

bool functionExists(string& funcName, TestFunction*testFunctions, int*functionIndex)
{
    for (int i = 0; i < NUM_OF_FUNCTIONS; i++) {
        if (((testFunctions[i].functionName).compare(funcName)) == 0) {
            *functionIndex = i;
            return true;
        }
    }
    return false;
}

void Usage(TestFunction*testFunctions, string funcName = "", int*functionIndex = 0)
{
    if (funcName.size() > 0) {
        if (functionExists(funcName, testFunctions, functionIndex)) {
            cout << testFunctions[*functionIndex].usage << endl;
            return;
        }
    }
    cout << "FUNCTION USAGE-------------------------------------FUNCTION USAGE" << endl;
    cout << "function name param=value&param=value" << endl << endl;
    cout << "Add  -h after any function name to print out the function usage." << endl << endl;
    cout << "Press 'enter' at any time to receive this help message again." << endl << endl;
    cout << "Available functions are:\n" << endl;
    for (int i = 0; i < NUM_OF_FUNCTIONS; i++) {
        cout << testFunctions[i].functionName << endl;
    }
    return;
}

void signal_callback_handler(int signum)
{
    // lean up
    if (Service)
        Service->shutdown();
    if (Receiver)
        delete Receiver;
    if (myLogger)
        delete myLogger;
    if (testBus)
        delete testBus;

    cout << "Goodbye!" << endl;

    exit(signum);
}

bool checkRequiredSteps(TestFunction& test, TestFunction*testFunctions, int*functionIndex)
{
    vector<string> reqSteps = test.requiredSteps;
    for (vector<string>::const_iterator reqSteps_it = reqSteps.begin(); reqSteps_it != reqSteps.end(); ++reqSteps_it) {
        if ((reqSteps_it->compare("Service") == 0) && (!Service)) {
            cout << "Action not allowed.  Cannot run '" << test.functionName << "' without creating a service first (createservice)" << endl;
            return false;
        } else if ((reqSteps_it->compare("Sender") == 0) && (!didInitSend)) {
            cout << "Action not allowed.  Cannot run '" << test.functionName << "' without initializing a sender." << endl;
            string preReqApi = "initsend";
            if (functionExists(preReqApi, testFunctions,  functionIndex))
                Usage(testFunctions, preReqApi, functionIndex);
            return false;
        } else if ((reqSteps_it->compare("vecMessages") == 0) && (!vecMessages.size())) {
            cout << "Cannot send message.  Missing mandatory parameter message text." << endl;
            string preReqApi = "setmsg";
            if (functionExists(preReqApi, testFunctions, functionIndex))
                Usage(testFunctions, preReqApi, functionIndex);
            return false;
        }
    }
    return true;
}

void trim(string& str, const std::string& whitespace = " ")
{
    if (str.size() > 0) {
        unsigned strBegin = str.find_first_not_of(whitespace);
        if (strBegin == string::npos) {
            str = ""; // no content
            return;
        }

        unsigned strEnd = str.find_last_not_of(whitespace);
        if (strEnd == strBegin) {
            cout << "no content" << endl;
            str = "";     // no content
            return;
        }
        unsigned strRange = strEnd - strBegin + 1;
        str = str.substr(strBegin, strRange);
    }
}

bool processInput(const string& input, string& funcName, map<string, string>& params, TestFunction*testFunctions, int*functionIndex)
{
    // Check first if the user pressed enter.
    if (!input.size()) {
        return false;
    }
    unsigned spacePos = input.find(" ");
    funcName = input.substr(0, spacePos);
    if (!funcName.size()) {
        cout << "Incorrect input format. Please check usage format" << endl;
        return false;
    }
    // Make FUNCTION name lower case
    //transform( funcName.begin(), funcName.end(), funcName.begin(), ptr_fun <int, int> ( tolower ) );
    transform(funcName.begin(), funcName.end(), funcName.begin(), ::tolower);
    if (!functionExists(funcName, testFunctions, functionIndex)) {
        cout << "Incorrect Function name. Please check usage format" << endl;
        return false;
    }

    // Check if the function was sent in with a help command
    // This covers -h, --h, -help and --help
    if (input.find(" -h") != string::npos) {
        // Help requested
        return false;
    }

    // Now parse the parameters sent in and put them into a map
    string paramString = input.substr(spacePos + 1);
    if (input.size() == paramString.size())  // no parameters sent in so return early
        return true;
    trim(paramString, " ");

    istringstream iss(paramString);
    string singleParam;
    while (getline(iss, singleParam, '&')) {
        unsigned equalPos = singleParam.find("=");
        if (equalPos == string::npos) {
            cout << "Parameters were not entered in the correct format. Please check usage format." << endl;
            Usage(testFunctions);
            return false;
        }
        params[singleParam.substr(0, equalPos)] = singleParam.substr(equalPos + 1);
    }
    return true;
}


int main(int argc, char* argv[])
{
    TestFunction testFunctions[NUM_OF_FUNCTIONS];
    createListOfFunctions(testFunctions);
    Usage(testFunctions);
    if (argc > 1) {
        return 0;
    }

    // Allow CTRL+C to end application
    signal(SIGINT, signal_callback_handler);

    while (1) {
        cout << "> ";
        string input;
        string funcName;
        map<string, string> params;
        int functionIndex;
        getline(cin, input);
        if (processInput(input, funcName, params, testFunctions, &functionIndex)) {
            if (((testFunctions[functionIndex].functionName).compare(funcName)) == 0) {
                if (checkRequiredSteps(testFunctions[functionIndex], testFunctions, &functionIndex)) {
                    if (testFunctions[functionIndex].checkRequiredParams(params)) {
                        testFunctions[functionIndex].checkOptionalParams(params);
                        testFunctions[functionIndex].activateTest(params);

                    }
                }
            }
        } else
            Usage(testFunctions, funcName, &functionIndex);
    }
    return 0;
}
