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

#include <alljoyn/notification/NotificationText.h>

using namespace std;

NotificationText::NotificationText(string const& localeString, string const& text)
{
    //m_Locale = locale(localeString.c_str());
    m_LocaleString = localeString;
    m_Text = text;
}

void NotificationText::setLanguage(string const& localeString)
{
    //m_Locale = locale(localeString.c_str());
    m_LocaleString = localeString;
}

string const& NotificationText::getLanguage() const
{
    return m_LocaleString;
}

void NotificationText::setText(string const& text)
{
    m_Text = text;
}

string const& NotificationText::getText() const
{
    return m_Text;
}
