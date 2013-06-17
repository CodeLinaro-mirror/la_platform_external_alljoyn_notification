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
import java.util.UUID;

import org.alljoyn.bus.BusAttachment;

import com.iskoot.ioe.ns.commons.GenericLogger;

/* 
 * An interface to be implemented by all the NotificaionService dependent classes
 */
public interface NotificationService {
	
	/**
	 * SDK version
	 */
	public static final int PROTO_VERSION = 1;
	
	/**
	 * Create bus attachment or enable bus attachment creation for third part programmers 
	 * @param busAttachment
	 * @throws NotificationServiceException if the busAttachment is already exists
	 */
	public void initBus(BusAttachment busAttachment) throws NotificationServiceException;
	
	/**
	 * Create bus attachment or enable bus attachment creation for third part programmers
	 * @param busAddress
	 */
	//public void initBus(String busAddress);

	/**
	 * Establishes the notification sender service to later allow sending notifications 
	 * See {@link NotificationSender}
	 * @param deviceId device Id
	 * @param deviceNAme device name
	 * @param appId App ID
	 * @param appName App name	
	 * @param platformArgs Map: Key is a fully qualified class name as returned by Class.getName(); 
	 * <br>Value is an Object expected for the platform OS.
	 * <br><br>
	 * <b>For example:</b> <br>
	 * For Android provide as key "android.content.Context" and "Context" object as a value
	 * <br>
	 * @return NotificationSender Object
	 * @throws NotificationServiceException if a malfunction occurred on building NotificationService
	 */
	public NotificationSender initSend(String deviceId, String deviceName, UUID appId, String appName, Map<String, Object> platformArgs) throws NotificationServiceException;
	
	/**
	 * Establishes the notification receiver service to later receive notifications. 
	 * See {@link NotificationReceiver}
	 * @param receiver
	 * @param platformArgs Map: Key is a fully qualified class name as returned by Class.getName(); 
	 * <br>Value is an Object expected for the platform OS.
	 * <br><br>
	 * <b>For example:</b> <br>
	 * For Android provide as key "android.content.Context" and "Context" object as a value
	 * <br>
	 * @throws NotificationServiceException if a malfunction occurred on building NotificationService
	 */
	public void initReceive(NotificationReceiver receiver, Map<String, Object> platformArgs) throws NotificationServiceException;
	
	/**
	 * Stops notification sender service
	 * @throws NotificationServiceException Throws if the service wasn't started previously 
	 */
	public void stopSender() throws NotificationServiceException;
	
	/**
	 * Stops notification receiver service
	 * @throws NotificationServiceException Throws if the service wasn't started previously 
	 */
	public void stopReceiver() throws NotificationServiceException;
	
	/**
	 * Shutdown notification service
	 * @throws NotificationServiceException
	 */
	public void shutdown() throws NotificationServiceException;
	
	/**
	 * Set a logger Object to enable logging capabilities
	 * @param logger GenericLogger object 
	 */
	public void setLogger(GenericLogger logger);
		
}//NotificationService
