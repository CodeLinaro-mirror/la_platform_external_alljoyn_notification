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

#include <alljoyn/notification/common.h>

/**
 * Static non consts.
 */
const char InterfaceName[]            = "org.alljoyn.Notification";
const char SignalName[]               = "!notify >q >i >q >s >s >ay >s >a{iv} >a{ss} >a(ss)";
const char Version[]                  = "@Version>q";

const uint16_t version = 1;

/**
 * The interface name followed by the method signatures.
 *
 * See also .\inc\aj_introspect.h
 */
const char* NotificationInterface[] = {
    InterfaceName,                           /*The first entry is the interface name.*/
    SignalName,                              /*Signal at index 0 - See above for signature*/
    Version,
    NULL
};

/**
 * A NULL terminated collection of all interfaces.
 */
const AJ_InterfaceDescription NotificationInterfaces[] = {
    AJ_PropertiesIface,
    NotificationInterface,
    NULL
};

