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
#ifndef TESTLOGGER_H_
#define TESTLOGGER_H_

#include <iostream>
#include <alljoyn/notification/GenericLogger.h>

class SampleLogger : public GenericLogger {
  public:
    SampleLogger();
    virtual ~SampleLogger();
    Log::LogLevel setLogLevel(Log::LogLevel logLevel);
    Log::LogLevel getLogLevel();
    void debug(std::string const& Tag, std::string const& logText);
    void info(std::string const& Tag, std::string const& logText);
    void warn(std::string const& Tag, std::string const& logText);
    void error(std::string const& Tag, std::string const& logText);
    void fatal(std::string const& Tag, std::string const& logText);
  private:
    Log::LogLevel m_logLevel;
};

#endif /* TESTLOGGER_H_ */
