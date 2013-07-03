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

#include <alljoyn/notification/NotificationSender.h>
#include "NotificationConstants.h"

using namespace nsConsts;

_NotificationSender::_NotificationSender() : m_Count(0)
{
}

NotificationSender::NotificationSender() : m_Sender(0)
{
}

NotificationSender::NotificationSender(NotificationSender const& sender)
{
    m_Sender = sender.m_Sender;
    if (m_Sender)
        m_Sender->m_Count++;
}

NotificationSender::~NotificationSender()
{
    if (!m_Sender)
        return;

    m_Sender->m_Count--;
    if (m_Sender->m_Count == 0) {
        delete m_Sender;
        m_Sender = 0;
    }
}

void NotificationSender::setData(_NotificationSender* sender)
{
    _NotificationSender* oldSender = m_Sender;
    m_Sender = sender;
    if (m_Sender)
        m_Sender->m_Count++;
    if (oldSender) {
        oldSender->m_Count--;
        if (oldSender->m_Count == 0)
            delete oldSender;
    }
}

_NotificationSender& NotificationSender::operator*()
{
    if (m_Sender)
        return *m_Sender;
}

_NotificationSender* NotificationSender::operator->()
{
    return m_Sender;
}


