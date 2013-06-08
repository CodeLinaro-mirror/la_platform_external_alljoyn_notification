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

import org.alljoyn.bus.Variant;
import org.alljoyn.bus.annotation.BusSignalHandler;

import com.iskoot.ioe.commons.GenericLogger;

/**
 * The class used to receive AllJoyn session less signals
 */
class NotificationTransportConsumer implements NotificationTransport {
	private static final String TAG = "sag" + NotificationTransportConsumer.class.getSimpleName();
	
	/**
	 * Stores AJ BusObject identifier
	 */
	public static final String SERVICE_PATH = "/receiver";
	
	/**
	 * This method will be called by the AJ bus when a notification will be received
	 * @see com.iskoot.ioe.ns.NotificationTransport#notify
	 */
	@Override
	@BusSignalHandler(iface="org.alljoyn.Notification", signal="notify")
	public void notify(int protoVersion, int msgId, short messageType, String deviceId, String deviceName, byte[] appId, String appName, Map<Integer, Variant> attributes, Map<String, String> customAttributes, TransportNotificationText[] text) {
		SATransport saTransport = SATransport.getInstance(); 
		GenericLogger logger    = saTransport.getLogger();
		logger.debug(TAG, "Received Producer's signal id: " + msgId);
		saTransport.getBusAttachment().enableConcurrentCallbacks();
		ISuperAgent sendingChannel = saTransport.getSendingChannel();
		logger.debug(TAG, "Forwarding signal id: " + msgId);
		sendingChannel.notify(protoVersion, msgId, messageType, deviceId, deviceName, appId, appName, attributes, customAttributes, text);
	}//notify

}
