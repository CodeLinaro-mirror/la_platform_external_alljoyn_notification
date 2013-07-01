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
import com.iskoot.ioe.ns.commons.NativePlatform;
import com.iskoot.ioe.ns.commons.NativePlatformFactory;
import com.iskoot.ioe.ns.commons.NativePlatformFactoryException;

/**
 * The entry point of the Notification service <br>
 * The class is a singleton
 */
public class NotificationService  {
	private static final String TAG = "ioe" + NotificationService.class.getSimpleName();
	
	/**
	 * Initialize the class object
	 */
	private static final NotificationService SELF = new NotificationService();
	
	/**
	 * SDK version
	 */
	public static final int PROTO_VERSION = 1;
	
	/**
	 * Reference to transport object
	 */
	private Transport transport;
	
	/**
	 * Reference to native platform object
	 */
	private NativePlatform nativePlatform;
	
	/**
	 * Constructor
	 */
	private NotificationService() {}//constructor
	
	/**
	 * @return Returns the {@link NotificationService} object
	 */
	public static NotificationService getInstance() {
		return SELF;
	}//getInstance
	
	/**
	 * Create bus attachment or enable bus attachment creation for third part programmers 
	 * @param busAttachment
	 * @throws NotificationServiceException if the busAttachment is already exists
	 */
	public void initBus(BusAttachment busAttachment) throws NotificationServiceException {
		init();
		transport.setBusAttachment(busAttachment);
	}
	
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
	public NotificationSender initSend(String deviceId, String deviceName, UUID appId, String appName, Map<String, Object> platformArgs) throws NotificationServiceException {
		init();
		
		GenericLogger logger = nativePlatform.getNativeLogger();
		
		if ( appId == null ) {
			logger.error(TAG, "The appId must be set");
			throw new NotificationServiceException("appId must be set");
		}
		
		if ( appName == null || "".equals(appName) ) {
			logger.error(TAG, "The appName must be set");
			throw new NotificationServiceException("appName must be set");
		}	
		
		if ( deviceId == null || "".equals(deviceId) ) {
			logger.error(TAG, "The deviceId must be set");
			throw new NotificationServiceException("uniqueId must be set");
		}
		
		if ( deviceName == null || "".equals(deviceName) ) {
			logger.error(TAG, "The deviceName must be set");
			throw new NotificationServiceException("deviceName must be set");
		}	
			
		logger.debug(TAG, "Init Send invoked, calling Transport");
		boolean transportStartRes = transport.startSenderTransport(platformArgs);
		if ( !transportStartRes ){
			throw new NotificationServiceException("Failed to start Notification Service");
		}
		
		logger.debug(TAG, "Creating and returning NotificationSender");
		return new NotificationSenderImpl(deviceId, deviceName,appId, appName);
	}//initSend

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
	public void initReceive(NotificationReceiver receiver, Map<String, Object> platformArgs) throws NotificationServiceException {
		init();
		
		GenericLogger logger = nativePlatform.getNativeLogger();
		logger.debug(TAG, "Init Receive called, calling Transport");
		if ( receiver == null ) {
			throw new NotificationServiceException("NotificationReceiver interface should be implemented in order to receive notifications, received null pointer");
		}
		transport.setNotificationReceiver(receiver);
		boolean transportStartRes = transport.startReceiverTransport(platformArgs);
		if ( !transportStartRes ){
			throw new NotificationServiceException("Failed to start Notification Service");
		}
	}//initReceive

	/**
	 * Set a logger Object to enable logging capabilities
	 * @param logger GenericLogger object 
	 * @throws NotificationServiceException Is thrown if failed to set a logger
	 */	
	public void setLogger(GenericLogger logger) throws NotificationServiceException {
		init();
		
		if ( logger == null ) {
			throw new NullPointerException("Provided logger is NULL");
		}
		nativePlatform.setNativeLogger(logger);
	}//setLogger

	/**
	 * Shutdown notification service
	 * @throws NotificationServiceException
	 */
	public void shutdown() throws NotificationServiceException {
		init();
		transport.shutdown();
	}//shutdown

	/**
	 * Stops notification sender service
	 * @throws NotificationServiceException Throws if the service wasn't started previously 
	 */
	public void stopSender() throws NotificationServiceException {
		init();
		transport.stopSender();
	}//stopSender

	/**
	 * Stops notification receiver service
	 * @throws NotificationServiceException Throws if the service wasn't started previously 
	 */
	public void stopReceiver() throws NotificationServiceException {
		init();
		transport.stopReceiver();
	}//stopReceiver

	//=========================================================//
	
	/**
	 * Initializes the {@link NotificationService} object
	 * @throws NotificationServiceException Is thrown if failed to initialized the object
	 */
	private void init() throws NotificationServiceException {
		if ( nativePlatform != null &&  transport != null ) {
			return;
		}
		
		try {
			nativePlatform       = NativePlatformFactory.getPlatformObject();
			GenericLogger logger = nativePlatform.getNativeLogger();
			logger.info(TAG,  "Notification Service created");
			transport = Transport.getInstance();
		} catch (NativePlatformFactoryException npfe) {
			throw new NotificationServiceException("Failed to create Notification Service: " + npfe.getMessage());			
		} catch (Exception e) {
			throw new NotificationServiceException("Failed to create Notification Service: General Error");
		}
	}//init
	
}//NotificationServiceImpl
