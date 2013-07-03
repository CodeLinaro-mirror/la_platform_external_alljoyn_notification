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
#include "SampleLogger.h"
#include <stdio.h>

using namespace std;

SampleLogger::SampleLogger()
{

}
SampleLogger::~SampleLogger()
{

}

Log::LogLevel SampleLogger::setLogLevel(Log::LogLevel newLogLevel)
{
    Log::LogLevel prevLogLevel = m_logLevel;
    m_logLevel = newLogLevel;
    return prevLogLevel;
}

Log::LogLevel SampleLogger::getLogLevel()
{
    return m_logLevel;
}

void SampleLogger::debug(std::string const& Tag, std::string const& logText)
{
    if (m_logLevel >= Log::LEVEL_DEBUG)
        fprintf(stderr, "[DEBUG]: %s: %s\n", Tag.c_str(), logText.c_str());
}

void SampleLogger::info(std::string const& Tag, std::string const& logText)
{
    if (m_logLevel >= Log::LEVEL_INFO)
        fprintf(stderr, "[INFO] : %s: %s\n", Tag.c_str(), logText.c_str());
}
void SampleLogger::warn(std::string const& Tag, std::string const& logText)
{
    if (m_logLevel >= Log::LEVEL_WARN)
        fprintf(stderr, "[WARN] : %s: %s\n", Tag.c_str(), logText.c_str());
}

void SampleLogger::error(std::string const& Tag, std::string const& logText)
{
    if (m_logLevel >= Log::LEVEL_ERROR)
        fprintf(stderr, "[ERROR]: %s: %s\n", Tag.c_str(), logText.c_str());
}

void SampleLogger::fatal(std::string const& Tag, std::string const& logText)
{
    if (m_logLevel >= Log::LEVEL_FATAL)
        fprintf(stderr, "[FATAL]: %s: %s\n", Tag.c_str(), logText.c_str());
}
