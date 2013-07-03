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
#include "TestFunction.h"

using namespace std;

TestFunction::TestFunction()
{
}

TestFunction::~TestFunction()
{
}

bool TestFunction::checkRequiredParams(map<string, string>& params)
{
    if (requiredParams.size() == 0)     // no required parameters to check
        return true;

    for (vector<string>::const_iterator reqParams_it = requiredParams.begin(); reqParams_it != requiredParams.end(); ++reqParams_it) {
        if (params.find(*reqParams_it) == params.end()) {
            cout << "Missing required parameter " << *reqParams_it << endl;
            cout << usage << endl;
            return false;
        }
    }
    return true;
}

void TestFunction::checkOptionalParams(map<string, string>& params)
{
    for (map<string, string>::const_iterator params_it = params.begin(); params_it != params.end(); ++params_it) {
        if (find(optionalParams.begin(), optionalParams.end(), params_it->first) == optionalParams.end()) {
            if (find(requiredParams.begin(), requiredParams.end(), params_it->first) == requiredParams.end()) {
                // Element is NOT in either vector so let the user know
                cout << "Parameter " << params_it->first << " is not a valid parameter for " << functionName << ". Ignoring value" << endl;
            }
        }
    }
}

