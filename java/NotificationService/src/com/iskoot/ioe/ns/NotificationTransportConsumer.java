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

package com.iskoot.ioe.ns;

import java.util.Map;

import org.alljoyn.bus.BusAttachment;
import org.alljoyn.bus.Variant;

import com.iskoot.ioe.ns.commons.GenericLogger;
import com.iskoot.ioe.ns.commons.NativePlatformFactory;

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
	 * Identify object that receives announce signals arrived from superagent
	 */
	public static final String FROM_SUPERAGENT_ANNOUNCE_RECEIVER_PATH  = "/announcement";
	
	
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
	 * This method will be called by the AJ bus when a notification will be received
	 * @see com.iskoot.ioe.ns.NotificationTransport#notify(int, java.lang.String, java.util.Map, com.iskoot.ioe.ns.TransportNotificationText[])
	 */
	@Override
	public void notify(int protoVersion, int msgId, short messageType, String deviceId, String deviceName, byte[] appId, String appName, Map<Integer, Variant> attributes, Map<String, String> customAttributes, TransportNotificationText[] text) {
		GenericLogger logger        = null;
		Transport transport         = Transport.getInstance();
		BusAttachment busAttachment = transport.getBusAttachment();
		busAttachment.enableConcurrentCallbacks();
		
		try {
			logger         	    = NativePlatformFactory.getPlatformObject().getNativeLogger();
			String sender = busAttachment.getMessageContext().sender;
			logger.debug(TAG, "Received notification from: '" + sender + "' by '" + servicePath + "' object, notification id: '" + msgId + "', handling");
			
			//If super agent still not found and we received signal in the SuperAgent object
			//then handle such signal appropriately
			if ( !transport.getIsSuperAgentFound() && FROM_SUPERAGENT_RECEIVER_PATH.equals(servicePath) ) {
				logger.debug(TAG, "The received notification id: '" + msgId + "' is a first SuperAgent notification, remove producer handling and handle current received message");
				transport.onReceivedFirstSuperAgentNotification(sender);
			}
			
			logger.debug(TAG, "Forwarding the received notification id: '" + msgId + "' to PayloadAdapter");
			PayloadAdapter.receivePayload(protoVersion, msgId, sender, messageType, deviceId, deviceName, appId, appName, attributes, customAttributes, text);
		} catch (NotificationServiceException nse) {
			logger.error(TAG, "Failed to read the received notification, Error: " + nse.getMessage());
		}
		catch (Exception e) {  
			System.err.println(TAG + ": Unexpected error occured: " + e.getMessage());
		}
	}//notify

}
