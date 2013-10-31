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
#include <alljoyn/services_common/GenericLogger.h>

/**
 * An example of a Logger class implementing the Generic Logger
 * This class will write the log line to the screen
 */
class SampleLogger : public ajn::services::GenericLogger {
  public:

    /**
     * Constructor
     */
    SampleLogger();

    /**
     * Destructor
     */
    ~SampleLogger();

    /**
     * Set the log level
     * @param logLevel
     * @return previous loglevel
     */
    ajn::services::Log::LogLevel setLogLevel(ajn::services::Log::LogLevel logLevel);

    /**
     * Get the current logLevel
     * @return current logLevel
     */
    ajn::services::Log::LogLevel getLogLevel();

    /**
     * log in debug mode assuming current loglevel is debug
     * @param Tag
     * @param logText
     */
    void debug(const char* Tag, const char* logText);

    /**
     * log in info mode assuming current loglevel is info or less
     * @param Tag
     * @param logText
     */
    void info(const char* Tag, const char* logText);

    /**
     * log in warn mode assuming current loglevel is warn or less
     * @param Tag
     * @param logText
     */
    void warn(const char* Tag, const char* logText);

    /**
     * log in error mode assuming current loglevel is error or less
     * @param Tag
     * @param logText
     */
    void error(const char* Tag, const char* logText);

    /**
     * log in fatal mode assuming current loglevel is fatal or less
     * @param Tag
     * @param logText
     */
    void fatal(const char* Tag, const char* logText);

  private:

    /**
     * current log level
     */
    ajn::services::Log::LogLevel m_logLevel;
};

#endif /* TESTLOGGER_H_ */
