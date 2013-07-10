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

#include "NotificationAnnounceListener.h"
#include "NotificationConstants.h"
#include "NotificationService.h"
#include "Transport.h"

using namespace ajn;
using namespace qcc;
using namespace nsConsts;
using namespace ajn::services;

NotificationAnnounceListener::NotificationAnnounceListener() :
    AnnounceHandlerApi::AnnounceListener(), m_IgnoreAnnounce(false), TAG(TAG_NOTIFICATION_ANNOUNCE_LISTENER)
{

}

NotificationAnnounceListener::~NotificationAnnounceListener()
{

}

void NotificationAnnounceListener::Announce(int version, int port, const char* busName, const ObjectDescriptions& objectDescs, const AboutData& aboutData)
{
    if (m_IgnoreAnnounce)
        return;

    GenericLogger* logger = NotificationService::getInstance()->getLogger();
    if (logger)
        logger->debug(TAG, "Received Announce Signal");

    for (AboutClient::ObjectDescriptions::const_iterator it = objectDescs.begin(); it != objectDescs.end(); ++it) {
        std::vector<qcc::String> interfaces = it->second;
        std::vector<qcc::String>::const_iterator interfaceIter;

        for (interfaceIter = interfaces.begin(); interfaceIter != interfaces.end(); ++interfaceIter) {
            if (0 == interfaceIter->compare(AJ_SA_INTERFACE_NAME)) {
                if (logger)
                    logger->debug(TAG, "Received announce of superAgent interface");

                if (Transport::getInstance()->listenToSuperAgent(busName, true) == ER_OK) {
                    m_IgnoreAnnounce = true;
                    if (logger)
                        logger->info(TAG, "Filtering for SuperAgent messages");
                }
                return;
            }
        }
    }
}


