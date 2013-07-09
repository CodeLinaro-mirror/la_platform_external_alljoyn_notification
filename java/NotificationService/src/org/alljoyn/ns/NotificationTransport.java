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

package org.alljoyn.ns;

import java.util.Map;

import org.alljoyn.bus.BusObject;
import org.alljoyn.bus.Variant;
import org.alljoyn.bus.annotation.BusInterface;
import org.alljoyn.bus.annotation.BusSignal;

/** 
 * The interface used to send and receive "session less" notification signals  
 */
@BusInterface (name = NotificationTransport.IF_NAME)
interface NotificationTransport extends BusObject {
	
	public static final String IF_NAME = "org.alljoyn.Notification"; 
	
	/**
	 * Use the method to send or receive AJ session less signal
	 * @param version The version of the message signature 
	 * @param msgId The notification message id
	 * @param messageType Notification message type id
	 * @param deviceId Device Id
	 * @param deviceName Device Name
	 * @param appId App Id 
	 * @param appName App Name
	 * @param attributes Attributes key-value pair
	 * @param customAttributes customAttributes
	 * @param text Array of NotificationText objects
	 */
	@BusSignal(signature = "qiqssaysa{iv}a{ss}ar")
	public void notify(int version, int msgId, short messageType, String deviceId, String deviceName, byte[] appId, String appName, Map<Integer, Variant> attributes, Map<String, String> customAttributes, TransportNotificationText[] text); 
}
