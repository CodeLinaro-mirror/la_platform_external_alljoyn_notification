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

#ifndef TESTFUNCTION_H_
#define TESTFUNCTION_H_

#include <algorithm>
#include <map>
#include <vector>
#include <string>

class TestFunction {
  public:
    TestFunction();
    virtual ~TestFunction();

    bool checkRequiredParams(std::map<std::string, std::string>& params);
    void checkOptionalParams(std::map<std::string, std::string>& params);

    std::string functionName;
    std::string usage;
    std::vector<std::string> requiredParams;
    std::vector<std::string> optionalParams;
    std::vector<std::string> requiredSteps;
    bool (*activateTest)(std::map<std::string, std::string>& params);

};

#endif /* TESTFUNCTION_H_ */
