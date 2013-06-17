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

package com.iskoot.ioe.superagent.transport;

import java.util.Map;

import org.alljoyn.bus.BusObject;
import org.alljoyn.bus.Variant;
import org.alljoyn.bus.annotation.BusInterface;
import org.alljoyn.bus.annotation.BusSignal;

/**
 * The interface used to send and receive "session less" notification signals  
 */
@BusInterface (name = "org.alljoyn.Notification")
interface NotificationTransport extends BusObject {
	
	/**
	 * Use the method to send or receive AJ session less signal
	 * @param protoVersion protoVersion The SDK version we use
	 * @param msgId The notification id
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
	public void notify(int protoVersion, int msgId, short messageType, String deviceId, String deviceName, byte[] appId, String appName, Map<Integer, Variant> attributes, Map<String, String> customAttributes, TransportNotificationText[] text); 
}
