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

import org.alljoyn.bus.BusAttachment;
import org.alljoyn.bus.Variant;
import org.alljoyn.ns.commons.GenericLogger;
import org.alljoyn.ns.commons.NativePlatformFactory;
import org.alljoyn.ns.commons.NativePlatformFactoryException;


/*
 * The class used to receive AllJoyn session less signals
 */
class NotificationTransportConsumer implements NotificationTransport, NotificationTransportSuperAgent {
	private static final String TAG = "ioe" + NotificationTransportConsumer.class.getSimpleName();
	
	/**
	 * Identify object that receives signals arrived from producer
	 */
	public static final String FROM_PRODUCER_RECEIVER_PATH    = "/producerReceiver";

	/**
	 * Identify object that receives signals arrived from superagent
	 */
	public static final String FROM_SUPERAGENT_RECEIVER_PATH  = "/superagentReceiver";
	
	/**
	 * The service path identifying the object 
	 */
	private String servicePath;
	
	/**
	 * The object service path
	 * @param objServicePath
	 */
	public NotificationTransportConsumer(String objServicePath) {
		servicePath = objServicePath;
	}

	/**
	 * Return the object service path
	 * @return
	 */
	public String getServicePath() {
		return servicePath;
	}

	/**
	 * This method will be called by the AJ bus when a notification is received
	 * @see org.alljoyn.ns.NotificationTransport#notify(int, int, short, String, String, byte[], String, Map, Map, TransportNotificationText[])
	 */
	@Override
	public void notify(int version, int msgId, short messageType, String deviceId, String deviceName, byte[] appId, String appName, Map<Integer, Variant> attributes, Map<String, String> customAttributes, TransportNotificationText[] text) {
		
		Transport transport         = Transport.getInstance();
		BusAttachment busAttachment = transport.getBusAttachment();
		busAttachment.enableConcurrentCallbacks();
		
		try {
			
			GenericLogger logger = NativePlatformFactory.getPlatformObject().getNativeLogger();
			
			try {
				String sender = busAttachment.getMessageContext().sender;
				logger.debug(TAG, "Received notification from: '" + sender + "' by '" + servicePath + "' object, notification id: '" + msgId + "', handling");
				
				//If super agent still not found and we received signal in the SuperAgent object
				//then handle such signal appropriately
				if ( !transport.getIsSuperAgentFound() && FROM_SUPERAGENT_RECEIVER_PATH.equals(servicePath) ) {
					logger.debug(TAG, "The received message id: '" + msgId + "' is the first we received from a SuperAgent, remove producer handling and handle current received message");
					transport.onReceivedFirstSuperAgentNotification(sender);
				}
				
				logger.debug(TAG, "Forwarding the received notification id: '" + msgId + "' to PayloadAdapter");
				PayloadAdapter.receivePayload(version, msgId, sender, messageType, deviceId, deviceName, appId, appName, attributes, customAttributes, text);
			} catch (NotificationServiceException nse) {
				logger.error(TAG, "Failed to read the received notification, Error: " + nse.getMessage());
			}
		}
		catch (NativePlatformFactoryException npfe) {
			System.err.println(TAG + ": Unexpected error occured: " + npfe.getMessage());
		}
	}//notify

}
